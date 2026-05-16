#pragma once
#ifdef DEBUGGER

#include <ncurses.h>
#include "VM.hpp"
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>

class Debugger {
public:
    Debugger(VM& vm, const std::string& filename) : vm(vm), filename(filename) {
        initscr();
        noecho();
        curs_set(0);
        keypad(stdscr, TRUE);
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);   // Registers
        init_pair(2, COLOR_YELLOW, COLOR_BLACK); // Variables
        init_pair(3, COLOR_GREEN, COLOR_BLACK);  // Code
        init_pair(4, COLOR_RED, COLOR_BLACK);    // PC highlight
        init_pair(5, COLOR_MAGENTA, COLOR_BLACK); // Header/Info

        show_landing_screen();

        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);

        reg_win = newwin(max_y - 10, 35, 0, 0);
        var_win = newwin(max_y - 10, 35, 0, 36);
        code_win = newwin(max_y - 10, max_x - 72, 0, 72);
        msg_win = newwin(9, max_x, max_y - 9, 0);
    }

    ~Debugger() {
        if (reg_win) delwin(reg_win);
        if (var_win) delwin(var_win);
        if (code_win) delwin(code_win);
        if (msg_win) delwin(msg_win);
        endwin();
    }

    void run() {
        update(); // Pierwszy render przed krokiem
        while (!vm.is_finished()) {
            int ch = wgetch(msg_win);
            if (ch == 'q') return;
            vm.step();
            update();
        }
        
        mvwprintw(msg_win, 2, 2, "Execution finished. Press 'q' to quit.");
        wrefresh(msg_win);
        while(wgetch(msg_win) != 'q');
    }

private:
    VM& vm;
    std::string filename;
    WINDOW *reg_win, *var_win, *code_win, *msg_win;

    void show_landing_screen() {
        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);
        
        struct stat st;
        long long file_size = 0;
        if (stat(filename.c_str(), &st) == 0) file_size = st.st_size;

        attron(COLOR_PAIR(5) | A_BOLD);
        mvprintw(max_y/2 - 5, max_x/2 - 15, "--- FLEX VM DEBUGGER ---");
        attroff(COLOR_PAIR(5) | A_BOLD);

        mvprintw(max_y/2 - 3, max_x/2 - 20, "Binary:    %s", filename.c_str());
        mvprintw(max_y/2 - 2, max_x/2 - 20, "Size:      %lld bytes", file_size);
        mvprintw(max_y/2 - 1, max_x/2 - 20, "Code:      %zu instructions", vm.get_instructions().size());
        mvprintw(max_y/2 + 0, max_x/2 - 20, "Symbols:   %zu strings", vm.get_string_pool().size());
        mvprintw(max_y/2 + 1, max_x/2 - 20, "Constants: %zu doubles", vm.get_constant_pool().size());

        attron(A_REVERSE);
        mvprintw(max_y/2 + 4, max_x/2 - 15, " Press any key to start ");
        attroff(A_REVERSE);
        
        refresh();
        getch();
        clear();
    }

    std::string disassemble(vm_instruction instr) {
        std::stringstream ss;
        std::string m = "INV";
        switch(instr.mnemonic) {
            case MOV:   m = "MOV"; break;
            case ADD:   m = "ADD"; break;
            case SUB:   m = "SUB"; break;
            case MUL:   m = "MUL"; break;
            case DIV:   m = "DIV"; break;
            case POW:   m = "POW"; break;
            case LOAD:  m = "LOAD"; break;
            case STORE: m = "STORE"; break;
        }

        ss << std::left << std::setw(6) << m;

        if (instr.mnemonic == MOV) {
            ss << "r" << (int)instr.operand1 << ", ";
            if (instr.operand2 < vm.get_constant_pool().size())
                ss << vm.get_constant_pool()[instr.operand2];
            else
                ss << "?" << (int)instr.operand2;
        } else if (instr.mnemonic == LOAD || instr.mnemonic == STORE) {
            ss << "r" << (int)instr.operand1 << ", ";
            if (instr.operand2 < vm.get_string_pool().size())
                ss << "[" << vm.get_string_pool()[instr.operand2] << "]";
            else
                ss << "[?" << (int)instr.operand2 << "]";
        } else {
            ss << "r" << (int)instr.operand1 << ", r" << (int)instr.operand2;
        }

        return ss.str();
    }

    void update() {
        // Registers
        werase(reg_win);
        box(reg_win, 0, 0);
        wattron(reg_win, COLOR_PAIR(1) | A_BOLD);
        mvwprintw(reg_win, 0, 2, " Registers ");
        wattroff(reg_win, COLOR_PAIR(1) | A_BOLD);
        const auto& regs = vm.get_vregs();
        for (int i = 0; i < 20 && i < (int)regs.size(); ++i) {
            mvwprintw(reg_win, i + 1, 2, "r%-2d: %8.2f", i, regs[i]);
        }

        // Variables
        werase(var_win);
        box(var_win, 0, 0);
        wattron(var_win, COLOR_PAIR(2) | A_BOLD);
        mvwprintw(var_win, 0, 2, " Variables ");
        wattroff(var_win, COLOR_PAIR(2) | A_BOLD);
        const auto& vars = vm.get_variables();
        int row = 1;
        for (auto const& [name, val] : vars) {
            if (row >= getmaxy(var_win) - 1) break;
            mvwprintw(var_win, row++, 2, "%-15s: %.2f", name.c_str(), val);
        }

        // Code
        werase(code_win);
        box(code_win, 0, 0);
        wattron(code_win, COLOR_PAIR(3) | A_BOLD);
        mvwprintw(code_win, 0, 2, " Disassembly ");
        wattroff(code_win, COLOR_PAIR(3) | A_BOLD);
        const auto& instrs = vm.get_instructions();
        size_t pc = vm.get_pc();
        int win_height = getmaxy(code_win) - 2;
        int start_idx = std::max(0, (int)pc - win_height / 2);
        
        row = 1;
        for (int i = start_idx; i < (int)instrs.size() && row <= win_height; ++i) {
            if (i == (int)pc) wattron(code_win, COLOR_PAIR(4) | A_BOLD);
            else wattron(code_win, COLOR_PAIR(3));

            mvwprintw(code_win, row++, 2, "%s %03d: %s", 
                (i == (int)pc ? "=>" : "  "), i, disassemble(instrs[i]).c_str());
            
            if (i == (int)pc) wattroff(code_win, COLOR_PAIR(4) | A_BOLD);
            else wattroff(code_win, COLOR_PAIR(3));
        }

        // Info
        werase(msg_win);
        box(msg_win, 0, 0);
        mvwprintw(msg_win, 0, 2, " Info ");
        mvwprintw(msg_win, 1, 2, "Binary: %s", filename.c_str());
        mvwprintw(msg_win, 2, 2, "PC: %zu / %zu", pc, instrs.size());
        mvwprintw(msg_win, 4, 2, "CONTROLS: [SPACE/ANY] Step  [q] Quit");
        
        wrefresh(reg_win);
        wrefresh(var_win);
        wrefresh(code_win);
        wrefresh(msg_win);
    }
};

#endif

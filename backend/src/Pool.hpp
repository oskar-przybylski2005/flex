#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>

using namespace std;

template <typename T>
class Pool {
public:
  Pool() {}

  // api for compiler to [register and] get T id
  uint8_t get_id(T val) {
    // if val doesnt exist in the table
		if (!val_to_id.contains(val))
      register_new_val(val);
    // return index for given val
    return val_to_id[val];
  }

	// api for emitter
	vector<T>& get_pool_vector(){
		return pool;
	}

  uint8_t get_placeholder(T val) {
    uint8_t id = pool.size();
    pool.push_back(val);
    return id;
  }

  void update(uint8_t id, T val) {
    pool[id] = val;
  }

private:
  vector<T> pool;
  unordered_map<T, uint8_t> val_to_id;

  void register_new_val(T val) {
    // calculate new id
    uint8_t id = pool.size();
    // add it to the vector
    pool.push_back(val);
    // and to the hashmap for easy val -> id translation
    val_to_id[val] = id;
  }
};

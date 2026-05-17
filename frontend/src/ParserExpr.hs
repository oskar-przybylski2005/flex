{-# LANGUAGE OverloadedStrings #-}
module ParserExpr (
    parseExpr,
    parseStmt,
    parseBlock,
    parseCall,
    term
) where

import Data.Text (Text)
import Text.Megaparsec
import qualified Text.Megaparsec.Char.Lexer as L
import Control.Monad.Combinators.Expr

import AST
import ParserCommon
import Control.Monad (void)

parseExpr :: Parser Expr
parseExpr = makeExprParser term table

term :: Parser Expr
term = parens parseExpr 
   <|> parseBlock
   <|> lexeme (ENum <$> number)
   <|> try parseCall
   <|> EVar <$> readSymbol
  where
    number = try L.float <|> L.decimal

parseCall :: Parser Expr
parseCall = do
    name <- readSymbol
    args <- parens (parseExpr `sepBy` symbol ",")
    return $ ECall name args

parseBlock :: Parser Expr
parseBlock = do
    void $ symbol "{"
    stmts <- many parseStmt
    res <- parseExpr
    void $ symbol "}"
    return $ EBlock stmts res

parseStmt :: Parser Stmt
parseStmt = (
  try varDef <|> 
  try varDec <|> 
  try varRedef
  ) <* optional (symbol ";")
  where
    varDef = do
      t <- readSymbol
      n <- readSymbol
      void $ symbol "="
      SVarDef t n <$> parseExpr
    varDec = SVarDec <$> readSymbol <*> readSymbol
    varRedef = do
      n <- readSymbol
      void $ symbol "="
      SVarRedef n <$> parseExpr

table :: [[Operator Parser Expr]]
table =
  [ [ InfixR (EBinOp Pow <$ symbol "^")]
  , [ binary "*" (EBinOp Mul)
    , binary "/" (EBinOp Div)
    ]
  , [ binary "+" (EBinOp Add)
    , binary "-" (EBinOp Sub)
    ]
  ]

binary :: Text -> (Expr -> Expr -> Expr) -> Operator Parser Expr
binary  name f = InfixL  (f <$ symbol name)

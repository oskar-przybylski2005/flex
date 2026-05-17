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
parseExpr = do
    e <- makeExprParser term table
    (do
        void $ symbol "?"
        trueBranch <- parseExpr
        void $ symbol ":"
        falseBranch <- parseExpr
        return $ EIf e trueBranch (Just falseBranch)
     ) <|> return e

term :: Parser Expr
term = parens parseExpr 
   <|> parseBlock
   <|> parseIf
   <|> try (lexeme (EBool True <$ symbol "true"))
   <|> try (lexeme (EBool False <$ symbol "false"))
   <|> lexeme (ENum <$> number)
   <|> try parseCall
   <|> EVar <$> readSymbol
  where
    number = try L.float <|> L.decimal

parseIf :: Parser Expr
parseIf = do
    void $ symbol "if"
    cond <- parens parseExpr
    trueBlock <- parseBlock
    falseBlock <- optional $ do
        void $ symbol "else"
        try parseIf <|> parseBlock
    return $ EIf cond trueBlock falseBlock

parseCall :: Parser Expr
parseCall = do
    name <- readSymbol
    args <- parens (parseExpr `sepBy` symbol ",")
    return $ ECall name args

parseBlock :: Parser Expr
parseBlock = do
    void $ symbol "{"
    items <- parseItem `sepEndBy` optional (symbol ";")
    void $ symbol "}"
    case reverse items of
      [] -> return $ EBlock [] Nothing
      (Right e : rest) -> return $ EBlock (map toStmt (reverse rest)) (Just e)
      (Left s : rest) -> return $ EBlock (map toStmt (reverse rest) ++ [s]) Nothing
  where
    parseItem = (Left <$> try parseStmt) <|> (Right <$> parseExpr)
    toStmt (Left s) = s
    toStmt (Right e) = SExpr e

parseStmt :: Parser Stmt
parseStmt = (
  try varDef <|> 
  try varDec <|> 
  try varRedef
  )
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
  , [ binary "<=" (EBinOp Leq)
    , binary ">=" (EBinOp Moq)
    , binary "<"  (EBinOp Less)
    , binary ">"  (EBinOp More)
    ]
  , [ binary "==" (EBinOp Eq)
    , binary "!=" (EBinOp Neq)
    ]
  , [ binary "&&" (EBinOp And) ]
  , [ binary "||" (EBinOp Or) ]
  ]

binary :: Text -> (Expr -> Expr -> Expr) -> Operator Parser Expr
binary  name f = InfixL  (f <$ symbol name)

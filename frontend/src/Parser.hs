{-# LANGUAGE OverloadedStrings #-}
module Parser (
    parseProgram,
    parseFn,
    parseArg
) where

import Data.Text (Text)
import Text.Megaparsec
import Control.Monad (void)

import AST
import ParserExpr
import ParserCommon

parseProgram :: Text -> Either ParserError Program
parseProgram input = 
    case runParser (sc *> many parseFn <* eof) "" input of
        Left bundle -> Left $ ParserError (errorBundlePretty bundle)
        Right p     -> Right p


parseFn :: Parser Fn
parseFn = do
  void $ symbol "fn"
  name <- readSymbol
  args <- parens (parseArg `sepBy` symbol ",") <|> return []

  tpOpt <- optional (symbol ":" *> readSymbol)
  let tp = case tpOpt of
        Just t  -> t
        Nothing -> "void"

  void $ symbol "="
  body <- parseExpr
  void $ optional $ symbol ";"
  return $ Fn name args tp body

parseArg :: Parser Arg
parseArg = do
  typeName <- readSymbol
  argName <- readSymbol
  return $ Arg typeName argName




 

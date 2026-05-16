{-# LANGUAGE OverloadedStrings #-}
module Parser (
    parseProgram
) where

import Data.Text (Text)
import Text.Megaparsec
import Control.Monad (void)

import AST
import ParserExpr
import ParserCommon

parseProgram :: Text -> Either ParserError Program
parseProgram input = 
    case runParser (sc *> many parseHL <* eof) "" input of
        Left bundle -> Left $ ParserError (errorBundlePretty bundle)
        Right p     -> Right p


parseHL :: Parser HLDeclaration
parseHL = HLFn  <$> parseFn <|>
					HLExp <$> parseExpr 
parseFn :: Parser Fn
parseFn = do
	void $ symbol "fn"
	name <- readSymbol
	void $ symbol "="
	body <- parseExpr
	return $ Fn name body





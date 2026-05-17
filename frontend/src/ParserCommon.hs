module ParserCommon (
  ParserError(..),
  Parser,
  sc, lexeme, symbol, readSymbol, parens
) where

import Data.Void
import Data.Text (Text)
import qualified Data.Text as T
import Text.Megaparsec
import Text.Megaparsec.Char
import qualified Text.Megaparsec.Char.Lexer as L

type Parser = Parsec Void Text
newtype ParserError = ParserError String
    deriving (Show, Eq)

parens :: Parser a -> Parser a
parens = between (symbol "(") (symbol ")")

sc :: Parser ()
sc = L.space
  space1                       
  (L.skipLineComment "--")      
  (L.skipBlockComment "-|" "|-") 

lexeme :: Parser a -> Parser a
lexeme = L.lexeme sc

symbol :: Text -> Parser Text
symbol = L.symbol sc

readSymbol :: Parser Text
readSymbol = lexeme $ T.pack <$> alphanumericSymbol
  where 
    alphanumericSymbol = (:) <$> letterChar <*> many (alphaNumChar <|> char '-' <|> char '_')

module Main where

import System.Environment (getArgs)
import qualified Data.Text.IO as TIO
import Parser (parseProgram)
import ParserCommon (ParserError(..))
import JsonEmitter (emitJson)

main :: IO ()
main = do
  args <- getArgs
  let fileName = case args of
        (a:_) -> a
        _     -> error "No file was specified!"
  content <- TIO.readFile fileName
  case parseProgram content of
    Left (ParserError err) -> putStrLn $ "Error: " ++ err
    Right prog -> do
      print prog
      emitJson fileName prog

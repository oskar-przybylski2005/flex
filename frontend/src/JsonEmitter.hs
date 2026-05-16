module JsonEmitter (emitJson) where

import AST (Program)
import Data.Aeson (encode)
import qualified Data.ByteString.Lazy as BSL
import System.FilePath (takeFileName)

emitJson :: FilePath -> Program -> IO ()
emitJson filePath prog = do
    let nameOnly = takeFileName filePath
        sanitizedName = map (\c -> if c == '.' then '_' else c) nameOnly
        outPath = "ast_" ++ sanitizedName ++ ".json"
    BSL.writeFile outPath (encode prog)
    putStrLn $ "AST exported to " ++ outPath

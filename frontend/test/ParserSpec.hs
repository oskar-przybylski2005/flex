{-# LANGUAGE OverloadedStrings #-}
module ParserSpec (spec) where

import Test.Hspec
import Text.Megaparsec (runParser)
import Parser
import AST
import ParserCommon

spec :: Spec
spec = do
  describe "parseArg" $ do
    it "parses a single argument" $ do
      runParser (sc *> parseArg) "" "int x" `shouldBe` Right (Arg "int" "x")
      runParser (sc *> parseArg) "" "float my_val" `shouldBe` Right (Arg "float" "my_val")

  describe "parseFn" $ do
    it "parses a function without arguments" $ do
      runParser (sc *> parseFn) "" "fn main() = 0" `shouldBe` 
        Right (Fn "main" [] (ENum 0.0))

    it "parses a function with arguments" $ do
      runParser (sc *> parseFn) "" "fn add(int a, int b) = a + b" `shouldBe`
        Right (Fn "add" [Arg "int" "a", Arg "int" "b"] (EBinOp Add (EVar "a") (EVar "b")))

    it "parses a function with a block body" $ do
      runParser (sc *> parseFn) "" "fn test(int x) = { int y = x * 2; y + 1 }" `shouldBe`
        Right (Fn "test" [Arg "int" "x"] (EBlock [SVarDef "int" "y" (EBinOp Mul (EVar "x") (ENum 2.0))] (EBinOp Add (EVar "y") (ENum 1.0))))

  describe "parseProgram" $ do
    it "parses multiple functions" $ do
      let input = "fn f1() = 1; fn f2(int x) = x"
      parseProgram input `shouldBe` Right [Fn "f1" [] (ENum 1.0), Fn "f2" [Arg "int" "x"] (EVar "x")]

    it "handles comments" $ do
      let input = "-- line comment\nfn f() = 1\n-| block\ncomment |- fn g() = 2"
      parseProgram input `shouldBe` Right [Fn "f" [] (ENum 1.0), Fn "g" [] (ENum 2.0)]

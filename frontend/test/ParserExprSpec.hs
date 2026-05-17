{-# LANGUAGE OverloadedStrings #-}
module ParserExprSpec (spec) where

import Test.Hspec
import Text.Megaparsec (runParser)
import ParserExpr
import AST
import ParserCommon

spec :: Spec
spec = do
  describe "parseExpr" $ do
    it "parses a number" $ do
      runParser (sc *> parseExpr) "" "123" `shouldBe` Right (ENum 123.0)
      runParser (sc *> parseExpr) "" "123.45" `shouldBe` Right (ENum 123.45)

    it "parses a variable" $ do
      runParser (sc *> parseExpr) "" "x" `shouldBe` Right (EVar "x")
      runParser (sc *> parseExpr) "" "my_var" `shouldBe` Right (EVar "my_var")

    it "parses a function call" $ do
      runParser (sc *> parseExpr) "" "foo()" `shouldBe` Right (ECall "foo" [])
      runParser (sc *> parseExpr) "" "bar(1, x, baz(2))" `shouldBe` 
        Right (ECall "bar" [ENum 1.0, EVar "x", ECall "baz" [ENum 2.0]])

    it "parses binary operations with correct precedence" $ do
      runParser (sc *> parseExpr) "" "1 + 2 * 3" `shouldBe` 
        Right (EBinOp Add (ENum 1.0) (EBinOp Mul (ENum 2.0) (ENum 3.0)))
      runParser (sc *> parseExpr) "" "1 * 2 + 3" `shouldBe` 
        Right (EBinOp Add (EBinOp Mul (ENum 1.0) (ENum 2.0)) (ENum 3.0))
      runParser (sc *> parseExpr) "" "2 ^ 3 ^ 4" `shouldBe` 
        Right (EBinOp Pow (ENum 2.0) (EBinOp Pow (ENum 3.0) (ENum 4.0)))

    it "parses parentheses" $ do
      runParser (sc *> parseExpr) "" "(1 + 2) * 3" `shouldBe` 
        Right (EBinOp Mul (EBinOp Add (ENum 1.0) (ENum 2.0)) (ENum 3.0))

    it "parses a block" $ do
      runParser (sc *> parseExpr) "" "{ int x = 5; x + 1 }" `shouldBe` 
        Right (EBlock [SVarDef "int" "x" (ENum 5.0)] (EBinOp Add (EVar "x") (ENum 1.0)))

  describe "parseStmt" $ do
    it "parses variable definition" $ do
      runParser (sc *> parseStmt) "" "int x = 10" `shouldBe` Right (SVarDef "int" "x" (ENum 10.0))
      runParser (sc *> parseStmt) "" "float y = 3.14;" `shouldBe` Right (SVarDef "float" "y" (ENum 3.14))

    it "parses variable declaration" $ do
      runParser (sc *> parseStmt) "" "int x" `shouldBe` Right (SVarDec "int" "x")

    it "parses variable redefinition" $ do
      runParser (sc *> parseStmt) "" "x = 20" `shouldBe` Right (SVarRedef "x" (ENum 20.0))

  describe "parseBlock" $ do
    it "parses multiple statements and an expression" $ do
      runParser (sc *> parseBlock) "" "{ int x; x = 10; x }" `shouldBe`
        Right (EBlock [SVarDec "int" "x", SVarRedef "x" (ENum 10.0)] (EVar "x"))

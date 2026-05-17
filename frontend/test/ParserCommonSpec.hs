{-# LANGUAGE OverloadedStrings #-}
module ParserCommonSpec (spec) where

import Test.Hspec
import Text.Megaparsec (runParser)
import ParserCommon

spec :: Spec
spec = do
  describe "symbol" $ do
    it "consumes trailing whitespace" $ do
      runParser (symbol "foo" <* symbol "bar") "" "foo   bar" `shouldBe` Right "foo"

  describe "readSymbol" $ do
    it "reads alphanumeric symbols starting with a letter" $ do
      runParser readSymbol "" "abc" `shouldBe` Right "abc"
      runParser readSymbol "" "a123" `shouldBe` Right "a123"
      runParser readSymbol "" "my-var_1" `shouldBe` Right "my-var_1"

    it "fails on symbols starting with a digit" $ do
      let res = runParser readSymbol "" "1abc"
      res `shouldSatisfy` \r -> case r of
        Left _ -> True
        Right _ -> False

  describe "parens" $ do
    it "parses content within parentheses" $ do
      runParser (parens readSymbol) "" "(abc)" `shouldBe` Right "abc"
      runParser (parens (symbol "foo")) "" "( foo )" `shouldBe` Right "foo"

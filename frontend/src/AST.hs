{-# LANGUAGE DeriveGeneric #-}
{-# LANGUAGE DeriveAnyClass #-}
module AST (
	Program,
	HLDeclaration(..),
	Fn(..),
	Expr(..),
	BinOp(..),
	Stmt(..)
) where

import Data.Text (Text)
import GHC.Generics (Generic)
import Data.Aeson (ToJSON)

type Program = [HLDeclaration]

data HLDeclaration 
	= HLFn Fn
	| HLExp Expr
    deriving (Show, Eq, Generic, ToJSON)

data Fn = Fn Text Expr
    deriving (Show, Eq, Generic, ToJSON)

data BinOp
	= Add
	| Sub
	| Mul
	| Div
	| Pow
    deriving (Show, Eq, Generic, ToJSON)

data Stmt
	= SVarDef Text Text Expr -- type symbol value
	| SVarDec Text Text 		 -- type symbol
	| SVarRedef Text Expr    -- symbol value
    deriving (Show, Eq, Generic, ToJSON)

data Expr 
	= ENum Float
	| EVar Text
	| EBlock [Stmt] Expr
	| EBinOp BinOp Expr Expr
    deriving (Show, Eq, Generic, ToJSON)

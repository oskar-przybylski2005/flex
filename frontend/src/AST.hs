{-# LANGUAGE DeriveGeneric #-}
{-# LANGUAGE DeriveAnyClass #-}
module AST (
  Program,
  Fn(..),
  Arg(..),
  Expr(..),
  BinOp(..),
  Stmt(..)
) where

import Data.Text (Text)
import GHC.Generics (Generic)
import Data.Aeson (ToJSON)

type Program = [Fn]

data Arg = Arg Text Text -- type name
    deriving (Show, Eq, Generic, ToJSON)

data Fn = Fn Text [Arg] Text Expr -- name args return_type body_block
    deriving (Show, Eq, Generic, ToJSON)

data BinOp
  = Add
  | Sub
  | Mul
  | Div
  | Pow
  | Less
  | More
  | Leq
  | Moq
  | Eq
  | Neq
  | And
  | Or
    deriving (Show, Eq, Generic, ToJSON)

data Stmt
  = SVarDef Text Text Expr -- type symbol value
  | SVarDec Text Text      -- type symbol
  | SVarRedef Text Expr    -- symbol value
  | SExpr Expr
    deriving (Show, Eq, Generic, ToJSON)

data Expr 
  = ENum Float
  | EBool Bool
  | EVar Text
  | ECall Text [Expr]
  | EBlock [Stmt] (Maybe Expr)
  | EIf Expr Expr (Maybe Expr)
  | EBinOp BinOp Expr Expr
    deriving (Show, Eq, Generic, ToJSON)

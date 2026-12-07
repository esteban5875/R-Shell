import {Value} from './types.ts'
import { AST_NODE, Ptr } from './block.ts'

export enum Operators {
    OR          =   "||", 
    AND         =   "&&",
    CMP         =   "==",
    GT          =   ">",
    LT          =   "<",
    NOTEQ       =   "!=",
    GTE         =   ">=",
    LTE         =   "<="
}

export class Expression extends AST_NODE {
    public Parent?: number | null;
    public Val_A: Value;
    public Val_B: Value;
    public Op:    Operators;
    public SubExpr?: Ptr | null;

    constructor(Val_a: Value, Val_b: Value, Op: Operators, SubExpr: Ptr | null, Parent: Ptr | null) 
    {
        super();
        this.Val_A = Val_a;
        this.Val_B = Val_b;
        this.Op = Op;
        this.SubExpr = SubExpr;
  }
}
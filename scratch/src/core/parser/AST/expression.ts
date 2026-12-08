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

// Value: inline copy. Expression: unallocated copy (parse time only).
// Ptr: arena address of a nested Expression (after allocation).
export type Operand = Value | Expression | Ptr

export class Expression extends AST_NODE {
    public Parent?: number | null;
    public Val_A: Operand;
    public Val_B: Operand;
    public Op:    Operators;

    constructor(Val_a: Operand, Val_b: Operand, Op: Operators, Parent: Ptr | null) 
    {
        super();
        this.Val_A = Val_a;
        this.Val_B = Val_b;
        this.Op = Op;
        this.Parent = Parent;
  }
}
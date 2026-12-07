import { AST_NODE } from "./block.ts";

export enum ValueTypes {
    STRING = "STRING",
    INT    = "INT",
    FLOAT  = "FLOAT",
    WORD   = "WORD",
    PATH   = "PATH",
    NULL   = "NULL"
}

export class Value extends AST_NODE {
    type: ValueTypes
    data: any

    constructor(type: ValueTypes, data: any) {
        super()
        this.type = type
        this.data = data
    }
}

export class Flag extends AST_NODE {
    name: string
    data: string | null

    constructor(name: string, data:string | null) {
        super()
        this.name = name
        this.data = data
    }
}

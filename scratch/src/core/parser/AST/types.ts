export enum Types {
    STRING = "STRING",
    INT    = "INT",
    FLOAT  = "FLOAT",
    WORD   = "WORD",
    NULL   = "NULL"
}

export type Value = {
    type: Types,
    data: any
}


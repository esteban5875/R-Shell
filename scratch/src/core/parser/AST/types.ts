export enum Types {
    STRING = "STRING",
    INT    = "INT",
    FLOAT  = "FLOAT",
    WORD   = "WORD",
    PATH   = "PATH",
    NULL   = "NULL"
}

export type Value = {
    type: Types,
    data: any
}

export type Flag = {
    name: string,
    data: string | null
}

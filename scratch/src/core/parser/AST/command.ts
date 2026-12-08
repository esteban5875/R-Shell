import { AST_NODE, Ptr } from './block.ts';
import { Flag, Value } from './types.ts';

export class Pipe extends AST_NODE {
    constructor(
        public readonly stages: Ptr[]
    ) { super(); }
}

export class Command extends AST_NODE {
    constructor(
        public readonly word: string,
        public readonly args: (Flag | Value)[] = [],
    ) { super(); }
}
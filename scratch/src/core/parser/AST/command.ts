import { AST_NODE, Ptr } from './block.ts';
import { Flag, Value } from './types.ts';

export class Command extends AST_NODE {
    constructor(
        public readonly word: string,
        public readonly args: (Flag | Value)[] = [],
        public readonly pipe: Ptr | null = null,
    ) { super(); }
}
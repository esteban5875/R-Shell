import * as Nodes from './AST/index.ts'
import { Lexer } from '../lexer/lexer.ts'
import { Token, TokenType } from '../lexer/types.ts'
import { Arena } from '../memory_sim/pool.ts'
import { Value } from './AST/types.ts';

export type ParseError = {
    message: string
    token:   Token | undefined
}

export type ParseResult = {
    root:   Nodes.Ptr       
    errors: ParseError[]
}

export class Parser {
    private lexer:  Lexer
    private arena:  Arena
    private errors: ParseError[] = []

    constructor(lexer: Lexer, arena: Arena = new Arena()) {
        this.lexer = lexer
        this.arena = arena
    }

    public parse = (): ParseResult => {
        throw new Error('not implemented')
    }

    private parse_word = (): Nodes.Ptr => {
        if (this.lexer.expect(TokenType.WORD)) {
            let newValue = new Value(Nodes.ValueTypes.WORD, this.lexer.current()?.data)
            this.arena.alloc(newValue);
            this.lexer.next()
            return newValue.addr
        }

        else {
            throw new TypeError(`Expected WORD type but instead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_int = (): Nodes.Ptr => {
        if(this.lexer.expect(TokenType.INT)) {
            let newValue = new Value(Nodes.ValueTypes.INT, Number(this.lexer.current()?.data))
            this.arena.alloc(newValue);
            this.lexer.next()
            return newValue.addr
        }

        else {
            throw new TypeError(`Expected INT type but instead got ${this.lexer.current()?.type}`)
        }
    }
}

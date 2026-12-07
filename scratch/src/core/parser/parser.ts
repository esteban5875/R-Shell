import * as Nodes from './AST/index.ts'
import { Lexer } from '../lexer/lexer.ts'
import { Token, TokenType } from '../lexer/types.ts'
import { Arena } from '../memory_sim/pool.ts'

export type ParseError = {
    message: string
    token:   Token | undefined
}

export type ParseResult = {
    root:   Nodes.Ptr        // Ptr to the top-level Actions/statement list (0 = NULL)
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

    // ---- Entry point -------------------------------------------------------

    public parse = (): ParseResult => {
        throw new Error('not implemented')
    }

    // ---- Token helpers -----------------------------------------------------

    private peek    = (): Token | undefined => { throw new Error('not implemented') }
    private advance = (): Token | undefined => { throw new Error('not implemented') }
    private check   = (type: TokenType, data?: string): boolean => { throw new Error('not implemented') }
    private match   = (type: TokenType, data?: string): boolean => { throw new Error('not implemented') }
    private expect  = (type: TokenType, message: string): Token | undefined => { throw new Error('not implemented') }
    private skipWhitespace = (): void => { throw new Error('not implemented') }
    private isAtEnd = (): boolean => { throw new Error('not implemented') }

    // ---- Error handling ----------------------------------------------------

    private error       = (message: string): void => { throw new Error('not implemented') }
    private synchronize = (): void => { throw new Error('not implemented') }

    // ---- Grammar rules -----------------------------------------------------

    // statements := statement (NEWLINE statement)*
    private parseStatements  = (parent: Nodes.Ptr | null): Nodes.Actions => { throw new Error('not implemented') }
    // statement  := if | command
    private parseStatement   = (parent: Nodes.Ptr | null): Nodes.Ptr => { throw new Error('not implemented') }

    // if   := 'if' expression NEWLINE statements [else]
    private parseIf          = (parent: Nodes.Ptr | null): Nodes.Ptr => { throw new Error('not implemented') }
    // else := 'else' statements
    private parseElse        = (parent: Nodes.Ptr): Nodes.Ptr => { throw new Error('not implemented') }

    // command := (BUILT_IN | WORD) (flag | value)* [PIPE command]
    private parseCommand     = (): Nodes.Ptr => { throw new Error('not implemented') }
    private parseArguments   = (): (Nodes.Flag | Nodes.Value)[] => { throw new Error('not implemented') }

    // expression := operand (OPERATOR operand)* with parenthesised sub-expressions
    private parseExpression  = (parent: Nodes.Ptr | null): Nodes.Ptr => { throw new Error('not implemented') }
    private parseOperator    = (): Nodes.Expression['Op'] | null => { throw new Error('not implemented') }

    // ---- Leaf parsing ------------------------------------------------------

    private parseValue       = (): Nodes.Value => { throw new Error('not implemented') }
    private parseFlag        = (): Nodes.Flag => { throw new Error('not implemented') }
    private parseString      = (): Nodes.Value => { throw new Error('not implemented') }
}

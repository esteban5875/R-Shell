import * as Nodes from './AST/index.ts'
import { Lexer } from '../lexer/lexer.ts'
import { Token, TokenType } from '../lexer/types.ts'
import { Arena } from '../memory_sim/pool.ts'
import { Value } from './AST/types.ts';

export enum Global {
    Global = "GLOBAL"
}

export type ParseError = {
    message: string
    token:   Token | undefined
}

export type ParseResult = {
    root:   Nodes.Ptr       
}

export class Parser {
    private lexer:  Lexer
    private arena:  Arena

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
            this.lexer.next()
            return this.arena.alloc(newValue);
        }

        else {
            throw new TypeError(`Expected WORD type but instead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_number = (): Nodes.Ptr => {
        if(this.lexer.expect(TokenType.INT) || this.lexer.expect(TokenType.FLOAT)) {
            let type     = this.lexer.expect(TokenType.INT) ? Nodes.ValueTypes.INT : Nodes.ValueTypes.FLOAT
            let newValue = new Value(type, Number(this.lexer.current()?.data))
            this.lexer.next()
            return this.arena.alloc(newValue);
        }

        else {
            throw new TypeError(`Expected INT type but instead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_string = (): Nodes.Ptr => {
        if(this.lexer.expect(TokenType.STRING_DELIM)){
            let string_data = ""
            let closed      = false
            while (!closed) {
                if (this.lexer.peek()?.type === TokenType.EOF && !closed) {
                    throw new TypeError("String not closed.")
                }

                if (this.lexer.current()?.type === TokenType.STRING_DELIM) {
                    closed = true;
                }

                string_data += this.lexer.current()?.data ?? "";
                this.lexer.next()
            }

            let newString = new Value(
                Nodes.ValueTypes.STRING,
                string_data
            )

            return this.arena.alloc(newString);
        }


        else {
            throw new TypeError(`Expected STRING but insetead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_value = (): Nodes.Ptr => {
        switch (this.lexer.current()?.type) {
            case TokenType.INT || TokenType.FLOAT:
               return this.parse_number()
            case TokenType.WORD:
                return this.parse_word()
            case TokenType.STRING_DELIM:
                return this.parse_string()
            default:
                throw new TypeError(`Expected Value but instead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_operator = (): Nodes.Operators => {
        let operator: Nodes.Operators

        switch (this.lexer.current()?.data) {
            case '&&':
                operator = Nodes.Operators.AND
                break;
            case '||':
                operator = Nodes.Operators.OR
                break;
            case '<':
                operator = Nodes.Operators.LT
                break;    
            case '>':
                operator = Nodes.Operators.GT
                break;
            case '>=':
                operator = Nodes.Operators.GTE
                break;
            case '<=':
                operator = Nodes.Operators.LTE
                break;
            case '==':
                operator = Nodes.Operators.CMP
                break;
            case '!=':
                operator = Nodes.Operators.NOTEQ
                break;
            default: 
                throw new TypeError(`Expected operator but instead got ${this.lexer.current()?.type}`)
        }

        this.lexer.next()
        return operator;
    }

    private parse_expression = (parent: Nodes.Ptr | Global.Global): Nodes.Ptr => {
        let value_a = this.parse_value()
        let operator = this.parse_operator()
        let value_b  = this.parse_value()

        const val_a = this.arena.get<Nodes.Value>(value_a)
        const val_b = this.arena.get<Nodes.Value>(value_b)

        if (!val_a || !val_b) {
            throw new TypeError(`Expected Value nodes in expression but got a null pointer`)
        }

        const parentPtr = parent === Global.Global ? null : parent
        let newExpression = new Nodes.Expression(val_a, val_b, operator, parentPtr);

        return this.arena.alloc(newExpression)
    }

    private parse_parenthesis = (parent: Nodes.Ptr |  Global.Global): Nodes.Ptr => {
        let depth = 0

        while (this.lexer.expect(TokenType.PARENTHESIS_OPEN)) {
            depth++
            this.lexer.next()
        }

        if (depth === 0) {
            throw new TypeError(`Expected '(' but instead got ${this.lexer.current()?.type}`)
        }

        const expression = this.parse_expression(parent)

        for (let i = 0; i < depth; i++) {
            if (!this.lexer.expect(TokenType.PARENTHESIS_CLOSE)) {
                throw new TypeError(`Expected ')' but instead got ${this.lexer.current()?.type}`)
            }
            this.lexer.next()
        }

        return expression
    }

    private parse_conditional = (parent:Nodes.Ptr | Global.Global) => {
        
    } 

}

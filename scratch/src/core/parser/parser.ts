import * as Nodes from './AST/index.ts'
import { Lexer } from '../lexer/lexer.ts'
import { Token, TokenType, identifyToken } from '../lexer/types.ts'
import { Arena } from '../memory_sim/pool.ts'
import { Value } from './AST/types.ts';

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
    private last_if: Nodes.Ptr | null = null   // the If an `else` on a following line attaches to

    constructor(lexer: Lexer, arena: Arena = new Arena()) {
        this.lexer = lexer
        this.arena = arena
    }

    public parse = (): ParseResult => {
        // Every top-level statement lives in the Program's statements[], so its address is their parent
        const programPtr = this.arena.reserve()
        const statements: Nodes.Ptr[] = []

        while (true) {
            while (this.lexer.expect(TokenType.NEWLINE) || this.lexer.expect(TokenType.WHITESPACE)) {
                this.lexer.next()
            }

            if (this.lexer.expect(TokenType.EOF)) break

            statements.push(this.parse_command(programPtr))

            this.skip_whitespace()
            if (!this.lexer.expect(TokenType.NEWLINE) && !this.lexer.expect(TokenType.EOF)) {
                throw new TypeError(`Expected end of statement but instead got ${this.lexer.current()?.type}`)
            }
        }

        return { root: this.arena.set(programPtr, new Nodes.Program(statements)) }
    }

    private parse_word = (): Value => {
        if (this.lexer.expect(TokenType.WORD)) {
            let newValue = new Value(Nodes.ValueTypes.WORD, this.lexer.current()?.data)
            this.lexer.next()
            return newValue;
        }

        else {
            throw new TypeError(`Expected WORD type but instead got ${this.lexer.current()?.type}`)
        }
    }

    // `$NAME` -> Value(REFERENCE, 'NAME')
    private parse_reference = (): Value => {
        if (this.lexer.expect(TokenType.REFERENCE)) {
            let newValue = new Value(Nodes.ValueTypes.REFERENCE, this.lexer.current()?.data.slice(1))
            this.lexer.next()
            return newValue;
        }

        else {
            throw new TypeError(`Expected REFERENCE type but instead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_number = (): Value => {
        if(this.lexer.expect(TokenType.INT) || this.lexer.expect(TokenType.FLOAT)) {
            let type     = this.lexer.expect(TokenType.INT) ? Nodes.ValueTypes.INT : Nodes.ValueTypes.FLOAT
            let newValue = new Value(type, Number(this.lexer.current()?.data))
            this.lexer.next()
            return newValue;
        }

        else {
            throw new TypeError(`Expected INT type but instead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_string = (): Value => {
        if(this.lexer.expect(TokenType.STRING_DELIM)){
            // Skip the opening delimiter; it is not part of the string's data
            this.lexer.next()

            let string_data = ""
            let closed      = false
            while (!closed) {
                const token = this.lexer.current()

                if (token === undefined || token.type === TokenType.EOF) {
                    throw new TypeError("String not closed.")
                }

                if (token.type === TokenType.STRING_DELIM) {
                    closed = true
                }
                else {
                    string_data += token.data
                }

                this.lexer.next()
            }

            let newString = new Value(
                Nodes.ValueTypes.STRING,
                string_data
            )

            return newString;
        }


        else {
            throw new TypeError(`Expected STRING but insetead got ${this.lexer.current()?.type}`)
        }
    }

    private parse_value = (): Value => {
        switch (this.lexer.current()?.type) {
            case TokenType.INT:
            case TokenType.FLOAT:
               return this.parse_number()
            case TokenType.WORD:
                return this.parse_word()
            case TokenType.REFERENCE:
                return this.parse_reference()
            case TokenType.STRING_DELIM:
                return this.parse_string()
            case TokenType.PATH:
            case TokenType.NULL: {
                const type  = this.lexer.expect(TokenType.PATH) ? Nodes.ValueTypes.PATH : Nodes.ValueTypes.NULL
                const value = new Value(type, this.lexer.current()?.data)
                this.lexer.next()
                return value
            }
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

    private parse_parenthesis = (type: TokenType.PARENTHESIS_OPEN | TokenType.PARENTHESIS_CLOSE): void => {
        if (!this.lexer.expect(type)) {
            throw new TypeError(`Expected ${type} but instead got ${this.lexer.current()?.type}`)
        }
        this.lexer.next()
    }

    // Returns copies: nothing is allocated for the result itself
    private parse_operand = (): Nodes.Value | Nodes.Expression => {
        this.skip_whitespace()

        if (this.lexer.expect(TokenType.PARENTHESIS_OPEN)) {
            this.parse_parenthesis(TokenType.PARENTHESIS_OPEN)
            const inner = this.parse_expression()
            this.skip_whitespace()
            this.parse_parenthesis(TokenType.PARENTHESIS_CLOSE)
            return inner
        }
        return this.parse_value()
    }

    // Commits an expression returned by parse_expression. The address is reserved first so
    // nested expressions get it as Parent at any depth; the finished node is stored once.
    private alloc_expression = (expr: Nodes.Expression, parent: Nodes.Ptr | null): Nodes.Ptr => {
        const ptr = this.arena.reserve()

        const val_a = expr.Val_A instanceof Nodes.Expression ? this.alloc_expression(expr.Val_A, ptr) : expr.Val_A
        const val_b = expr.Val_B instanceof Nodes.Expression ? this.alloc_expression(expr.Val_B, ptr) : expr.Val_B

        return this.arena.set(ptr, new Nodes.Expression(val_a, val_b, expr.Op, parent))
    }

    private parse_expression = (): Nodes.Expression => {
        const val_a = this.parse_operand()
        this.skip_whitespace()

        if (val_a instanceof Nodes.Expression && !this.lexer.expect(TokenType.OPERATOR)) {
            return val_a
        }

        const operator = this.parse_operator()
        const val_b    = this.parse_operand()
        this.skip_whitespace()

        return new Nodes.Expression(val_a, val_b, operator, null)
    }

    private parse_if = (parent: Nodes.Ptr): Nodes.Ptr => {
        if (!this.lexer.expect(TokenType.RESERVED_WORD) || this.lexer.current()?.data !== 'if') {
            throw new TypeError(`Expected 'if' but instead got ${this.lexer.current()?.type}`)
        }

        this.lexer.next()
        this.skip_whitespace()

        const condition = this.parse_expression()

        const ifPtr     = this.arena.reserve()
        const condPtr   = this.alloc_expression(condition, ifPtr)

        this.skip_whitespace()
        const action = this.parse_command(ifPtr)
        this.last_if = ifPtr

        return this.arena.set(ifPtr, new Nodes.If({ Nodes: [action] }, condPtr, parent))
    }

    private parse_else = (parent: Nodes.Ptr): Nodes.Ptr => {
        if (!this.lexer.expect(TokenType.RESERVED_WORD) || this.lexer.current()?.data !== 'else') {
            throw new TypeError(`Expected 'else' but instead got ${this.lexer.current()?.type}`)
        }
        
        // An else must hang off a finished If; it may in turn parent another If (`else if`)
        if (!(this.arena.get(parent) instanceof Nodes.If)) {
            throw new TypeError(`'else' must have an 'if' as its parent`)
        }

        this.lexer.next()
        this.skip_whitespace()

        const elsePtr = this.arena.reserve()
        const action  = this.parse_command(elsePtr)

        return this.arena.set(elsePtr, new Nodes.Else(parent, { Nodes: [action] }))
    }

    
    private skip_whitespace = (): void => {
        while (this.lexer.expect(TokenType.WHITESPACE)) {
            this.lexer.next()
        }
    }

    // `--name=value` -> Flag('--name', 'value'); `-a` -> Flag('-a', null)
    private parse_flag = (): Nodes.Flag => {
        if (!this.lexer.expect(TokenType.FLAG)) {
            throw new TypeError(`Expected FLAG but instead got ${this.lexer.current()?.type}`)
        }

        const raw = this.lexer.current()!.data
        this.lexer.next()

        const eq = raw.indexOf('=')
        if (eq === -1) return new Nodes.Flag(raw, null)

        const text = raw.slice(eq + 1)
        let value: Value
        switch (identifyToken(text)) {
            case TokenType.INT:   value = new Value(Nodes.ValueTypes.INT, Number(text));   break
            case TokenType.FLOAT: value = new Value(Nodes.ValueTypes.FLOAT, Number(text)); break
            case TokenType.PATH:  value = new Value(Nodes.ValueTypes.PATH, text);          break
            case TokenType.NULL:  value = new Value(Nodes.ValueTypes.NULL, text);          break
            default:              value = new Value(Nodes.ValueTypes.STRING, text)
        }

        return new Nodes.Flag(raw.slice(0, eq), value)
    }

    // A single command copy (Parent not set yet), stopping at a PIPE without consuming it
    private parse_stage = (): Nodes.Command => {
        if (!this.lexer.expect(TokenType.BUILT_IN) && !this.lexer.expect(TokenType.WORD)) {
            throw new TypeError(`Expected command but instead got ${this.lexer.current()?.type}`)
        }

        const word = this.lexer.current()!.data
        this.lexer.next()

        const args: (Nodes.Flag | Nodes.Value)[] = []

        this.skip_whitespace()
        while (!this.lexer.expect(TokenType.NEWLINE)
            && !this.lexer.expect(TokenType.EOF)
            && !this.lexer.expect(TokenType.PIPE)) {
            args.push(this.lexer.expect(TokenType.FLAG) ? this.parse_flag() : this.parse_value())
            this.skip_whitespace()
        }

        return new Nodes.Command(word, args)
    }

    // A statement: `if <expr> <statement>`, `else <statement>`, or a command / pipe
    private parse_command = (parent: Nodes.Ptr): Nodes.Ptr => {
        if (this.lexer.expect(TokenType.RESERVED_WORD)) {
            switch (this.lexer.current()?.data) {
                case 'if':
                    return this.parse_if(parent)
                case 'else': {
                    if (this.last_if === null) {
                        throw new TypeError(`'else' without a preceding 'if'`)
                    }
                    const ifPtr = this.last_if
                    this.last_if = null
                    return this.parse_else(ifPtr)
                }
            }
        }

        this.last_if = null   // a plain command ends any pending if/else pairing
        const first = this.parse_stage()
        return this.lexer.expect(TokenType.PIPE)
            ? this.parse_pipe(first, parent)
            : this.commit_command(first, parent)
    }

    private commit_command = (command: Nodes.Command, parent: Nodes.Ptr): Nodes.Ptr =>
        this.arena.set(this.arena.reserve(), new Nodes.Command(command.word, command.args, parent))

    // `a | b | c` -> Pipe([a, b, c]); the stages' parent is the Pipe
    private parse_pipe = (first: Nodes.Command, parent: Nodes.Ptr): Nodes.Ptr => {
        const stages: Nodes.Command[] = [first]

        while (this.lexer.expect(TokenType.PIPE)) {
            this.lexer.next()
            this.skip_whitespace()
            stages.push(this.parse_stage())
        }

        const pipePtr = this.arena.reserve()
        const ptrs    = stages.map(stage => this.commit_command(stage, pipePtr))

        return this.arena.set(pipePtr, new Nodes.Pipe(ptrs, parent))
    }

}

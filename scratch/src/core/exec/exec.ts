import * as Nodes from '../parser/AST/index.ts'
import { Arena } from '../memory_sim/pool.ts'
import { CommandTable } from './command_table.ts'

// What an operand evaluates to
export type Operand = number | string | boolean | null

export class Exec {
    private arena:      Arena
    private statements: Nodes.Ptr[]
    private variables:  Map<string, Operand>
    private commands:   CommandTable
    public  last_status: number = 0   // exit status of the last command that ran

    // `variables` holds what `$NAME` references resolve to (keyed without the `$`)
    constructor(arena: Arena, statements: Nodes.Ptr[], variables: Map<string, Operand> = new Map()) {
        this.arena      = arena
        this.statements = statements
        this.variables  = variables
        this.commands   = new CommandTable(arena)
    }

    public run = (): void => {
        for (const ptr of this.statements) {
            this.exec_statement(ptr)
        }
    }

    private exec_statement = (ptr: Nodes.Ptr): void => {
        const node = this.arena.get<Nodes.AST_NODE>(ptr)

        if (node === null) {
            throw new TypeError(`No node at address ${ptr}`)
        }

        if (node instanceof Nodes.Command)  return this.exec_command(node)
        if (node instanceof Nodes.Pipe)     return this.exec_pipe(node)
        if (node instanceof Nodes.If)       return this.exec_if(node)
        if (node instanceof Nodes.Else)     return this.exec_else(node)

        throw new TypeError(`Cannot execute node type ${node.constructor.name} at address ${ptr}`)
    }

    private exec_actions = (actions: Nodes.Actions): void => {
        for (const ptr of actions.Nodes) {
            this.exec_statement(ptr)
        }
    }

    // Turns a resolved reference back into a Value so built-ins only ever see Values and Flags
    private to_value = (operand: Operand): Nodes.Value => {
        if (operand === null)            return new Nodes.Value(Nodes.ValueTypes.NULL, 'NULL')
        if (typeof operand === 'number') return new Nodes.Value(
            Number.isInteger(operand) ? Nodes.ValueTypes.INT : Nodes.ValueTypes.FLOAT, operand)

        return new Nodes.Value(Nodes.ValueTypes.STRING, String(operand))
    }

    private exec_command = (command: Nodes.Command): void => {
        const builtin = this.commands.get(command.word)

        if (builtin === undefined) {
            // TODO: run an external program
            throw new Error(`${command.word}: command not found`)
        }

        const args = command.args.map(arg =>
            arg instanceof Nodes.Value && arg.type === Nodes.ValueTypes.REFERENCE
                ? this.to_value(this.resolve_value(arg))
                : arg)

        this.last_status = builtin(args)
    }

    private exec_pipe = (pipe: Nodes.Pipe): void => {
        // TODO: run each stage in pipe.stages, feeding one's output into the next
        throw new Error('not implemented')
    }

    // Resolves a Value to a plain JS value; references are looked up in `variables`
    private resolve_value = (value: Nodes.Value): Operand => {
        switch (value.type) {
            case Nodes.ValueTypes.INT:
            case Nodes.ValueTypes.FLOAT:
                return value.data as number
            case Nodes.ValueTypes.NULL:
                return null
            case Nodes.ValueTypes.REFERENCE:
                if (!this.variables.has(value.data)) {
                    throw new ReferenceError('Undefined reference $' + value.data)
                }
                return this.variables.get(value.data)!
            default:    // WORD, STRING, PATH
                return value.data as string
        }
    }

    // An operand is an inline Value or the address of a nested Expression
    private eval_operand = (operand: Nodes.Operand): Operand => {
        if (typeof operand === 'number') return this.eval_expression(operand)
        if (operand instanceof Nodes.Value) return this.resolve_value(operand)

        throw new TypeError('Unallocated expression found while executing')
    }

    private truthy = (value: Operand): boolean =>
        value !== null && value !== false && value !== 0 && value !== ''

    private eval_expression = (ptr: Nodes.Ptr): boolean => {
        const expr = this.arena.get<Nodes.Expression>(ptr)

        if (!(expr instanceof Nodes.Expression)) {
            throw new TypeError(`No expression at address ${ptr}`)
        }

        const a = this.eval_operand(expr.Val_A)
        const b = this.eval_operand(expr.Val_B)

        switch (expr.Op) {
            case Nodes.Operators.AND:   return this.truthy(a) && this.truthy(b)
            case Nodes.Operators.OR:    return this.truthy(a) || this.truthy(b)
            case Nodes.Operators.CMP:   return a === b
            case Nodes.Operators.NOTEQ: return a !== b
        }

        // <, >, <=, >= only compare two numbers or two strings
        if (typeof a !== typeof b || (typeof a !== 'number' && typeof a !== 'string')) {
            throw new TypeError(`Cannot compare ${typeof a} with ${typeof b} using '${expr.Op}'`)
        }

        switch (expr.Op) {
            case Nodes.Operators.LT:    return a < b!
            case Nodes.Operators.GT:    return a > b!
            case Nodes.Operators.LTE:   return a <= b!
            case Nodes.Operators.GTE:   return a >= b!
        }
    }

    private evaluate = (condition: Nodes.Ptr): boolean => this.eval_expression(condition)

    private exec_if = (node: Nodes.If): void => {
        node.executed = true
        node.isTrue   = this.evaluate(node.Condition)

        if (node.isTrue) {
            this.exec_actions(node.Action)
        }
    }

    // Runs only if its parent If was evaluated (executed) and its condition was false
    private exec_else = (node: Nodes.Else): void => {
        const parentIf = this.arena.get<Nodes.If>(node.Parent)

        if (!(parentIf instanceof Nodes.If)) {
            throw new TypeError(`Else at address ${node.addr} has no If parent`)
        }

        node.executed = true
        node.isTrue   = parentIf.executed && !parentIf.isTrue

        if (node.isTrue) {
            this.exec_actions(node.Action)
        }
    }
}

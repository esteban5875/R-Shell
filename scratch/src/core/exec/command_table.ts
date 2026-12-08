import * as Nodes from '../parser/AST/index.ts'
import { Arena } from '../memory_sim/pool.ts'

// A built-in receives the command's parsed arguments and returns an exit status (0 = success)
export type BuiltIn = (args: (Nodes.Flag | Nodes.Value)[]) => number

export class CommandTable {
    private table: Map<string, BuiltIn> = new Map()
    private arena: Arena

    constructor(arena: Arena) {
        this.arena = arena

        this.table.set('echo',   this.echo)
        this.table.set('cd',     this.cd)
        this.table.set('export', this.export)
        this.table.set('exit',   this.exit)
        this.table.set('unset',  this.unset)
        this.table.set('pwd',    this.pwd)
    }

    public has = (name: string): boolean => {
        return this.table.has(name)
    }

    public get = (name: string): BuiltIn | undefined => {
        return this.table.get(name)
    }

    // Looks the built-in up by name and runs it
    public run = (name: string, args: (Nodes.Flag | Nodes.Value)[]): number => {
        const builtin = this.table.get(name)

        if (builtin === undefined) {
            throw new TypeError(`Unknown built-in '${name}'`)
        }

        return builtin(args)
    }

    private echo = (args: (Nodes.Flag | Nodes.Value)[]): number => {
        // TODO: print the arguments separated by spaces
        throw new Error('not implemented')
    }

    private cd = (args: (Nodes.Flag | Nodes.Value)[]): number => {
        // TODO: change the working directory to the PATH argument
        throw new Error('not implemented')
    }

    private export = (args: (Nodes.Flag | Nodes.Value)[]): number => {
        // TODO: reserve a slot in this.arena, set a Value into it, and record NAME -> address
        // so `$NAME` references resolve to it
        throw new Error('not implemented')
    }

    private exit = (args: (Nodes.Flag | Nodes.Value)[]): number => {
        // TODO: stop the shell with the given status
        throw new Error('not implemented')
    }

    private unset = (args: (Nodes.Flag | Nodes.Value)[]): number => {
        // TODO: remove a variable previously set with export
        throw new Error('not implemented')
    }

    private pwd = (args: (Nodes.Flag | Nodes.Value)[]): number => {
        // TODO: print the current working directory
        throw new Error('not implemented')
    }
}

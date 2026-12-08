import { Lexer } from './core/lexer/lexer.ts'
import { Parser } from './core/parser/parser.ts'
import { Arena } from './core/memory_sim/pool.ts'

const input = [
    'echo "Hello World" | cat -n',
    'if $COUNT < 6 cd usr/bin',
    'else echo --level=3 done',
].join('\n')

const arena  = new Arena()
const parser = new Parser(new Lexer(input), arena)
const result = parser.parse()

console.log('root:', result.root)

// Every parsed node, in arena order (address 0 is NULL)
for (let ptr = 1; arena.get(ptr) !== null; ptr++) {
    const node = arena.get(ptr)!
    console.log(ptr, node.constructor.name, JSON.stringify(node))
}

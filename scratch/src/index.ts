import {Lexer} from './core/lexer/lexer.ts'

let test = new Lexer ('echo "Hello World" if 5 < 6 else cd usr/bin')

for (let index = 0; index < test.stream_size(); index++) {
    console.log(test.current())
    test.next()
}
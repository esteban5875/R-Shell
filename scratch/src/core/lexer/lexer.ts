import * as lexerTypes from './types.ts'

export class Lexer {
    private TokenStream: lexerTypes.Token[] = [];
    private Input:       string;
    private Token_Pos:   number = 0;

    constructor(Input: string) {
        this.Input       = Input
        this.Tokenize();
    }
    
    private Tokenize = (): void => {
        // Order matters: newline, whitespace, flags (with =value), multi-char
        // operators, single delimiters, then any run of ordinary characters
        // (words, numbers, paths such as ~/a/b, ./x, ../y, /etc/hosts).
        
        const Scanner = /\r?\n|[ \t]+|--?[a-zA-Z][\w-]*(?:=[^\s|&;()<>"]+)?|\|\||&&|!=|==|>=|<=|[=<>|()"]|[^\s"()|&<>=]+|./g;

        for (const match of this.Input.matchAll(Scanner)) {
            this.TokenStream.push(
                {
                    data: match[0],
                    type: lexerTypes.identifyToken(match[0])
                }
            )
        }

        if (this.TokenStream.at(-1)?.type !== lexerTypes.TokenType.EOF) {
            this.TokenStream.push({
                data: 'EOF',
                type: lexerTypes.TokenType.EOF
            })
        }
    }    

    public current = (): lexerTypes.Token | undefined => {
        return this.TokenStream[this.Token_Pos];
    }    

    public peek = () : lexerTypes.Token | undefined => {
        return this.TokenStream.at(this.Token_Pos + 1)
    }

    public expect = (Token: lexerTypes.TokenType) => {
        return this.current()?.type === Token;
    }

    public next = (): void => {
        this.Token_Pos++;
    }

    public stream_size = (): number => {
        return this.TokenStream.length
    }
}
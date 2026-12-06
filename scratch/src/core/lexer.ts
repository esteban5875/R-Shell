enum TokenType {
    BUILT_IN = 'BUILT_IN',
    RESERVED_WORD = 'RESERVED_WORD',
    OPERATOR = 'OPERATOR',
    PIPE = 'PIPE',
    WHITESPACE = "WHITESPACE",
    NEWLINE    = "NEWLINE",
    WORD = 'WORD'
}

const TokenPatterns: Record<TokenType, readonly (string | RegExp)[]> = {
    [TokenType.BUILT_IN]: ["echo", "cd", "pwd", "type", "export", "delete"],
    [TokenType.RESERVED_WORD]: ["if", "else"],
    [TokenType.OPERATOR]:     ["||", "&&", "+", "-"],
    [TokenType.PIPE]:          ["|"],    
    [TokenType.WHITESPACE]: [/^[ \t]+$/],
    [TokenType.NEWLINE]:    [/^\r?\n$/],
    [TokenType.WORD]:     [/^[a-z]+\d*$/i]
} as const;

export type Token = {
    data: string
    type: TokenType
}

export class Lexer {
    private TokenStream: Token[] = [];
    private Input:       string;
    private Token_Pos:   number = 0;

    constructor(Input: string) {
        this.Input       = Input
        this.Tokenize();
    }
    
    private Tokenize = (): void => {
        const Segmenter = new Intl.Segmenter("es", {granularity: "word"});
        const Segmented = Array.from(Segmenter.segment(this.Input));

        for (const { segment } of Segmented) {
            for (const [key, patterns] of Object.entries(TokenPatterns)) {
                const isMatch = patterns.some((pattern) => 
                    typeof pattern === "string"
                    ?      pattern === segment
                    :      pattern.test(segment)
                );

                if (isMatch){
                    this.TokenStream.push({
                        type: key as TokenType, 
                        data: segment,
                   });
                }
            }
        }
    }    

    public currrent = (): Token | undefined => {
        return this.TokenStream.at(this.Token_Pos);
    }    

    public next     = (): void => {
        this.Token_Pos++;
    }
}
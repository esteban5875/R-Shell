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
        const Segmenter = new Intl.Segmenter("es", {granularity: "word"});
        const Segmented = Array.from(Segmenter.segment(this.Input));
        
        for (const segment of Segmented) {
            this.TokenStream.push(
                {
                    data: segment.segment,
                    type: lexerTypes.identifyToken(segment.segment)
                }
            )
        }
    }    

    public current = (): lexerTypes.Token | undefined => {
        return this.TokenStream.at(this.Token_Pos);
    }    

    public next     = (): void => {
        this.Token_Pos++;
    }

    public stream_size = (): number => {
        return this.TokenStream.length
    }
}
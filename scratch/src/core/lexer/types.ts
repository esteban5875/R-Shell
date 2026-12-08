export enum TokenType {
    BUILT_IN            = 'BUILT_IN',
    RESERVED_WORD       = 'RESERVED_WORD',
    OPERATOR            = 'OPERATOR',
    PIPE                = 'PIPE',
    WHITESPACE          = 'WHITESPACE',
    NEWLINE             = 'NEWLINE',
    WORD                = 'WORD',
    INT                 = 'INT',
    FLOAT               = 'FLOAT',
    NULL                = 'NULL',
    REFERENCE           = 'REFERENCE',
    FLAG                = 'FLAG',
    PATH                = 'PATH',
    STRING_DELIM        = 'STRING_DELIM',
    PARENTHESIS_OPEN    = 'PARENTHESIS_OPEN',
    PARENTHESIS_CLOSE   = 'PARENTHESIS_CLOSE',
    UNKNOWN             = 'UNKNOWN',
    EOF                 = 'EOF'
}

export const TokenPatterns: Record<TokenType, readonly (string | RegExp)[]> = {
  [TokenType.WHITESPACE]:        [/^[ \t]+$/],
  [TokenType.NEWLINE]:           [/^\r?\n$/],
  [TokenType.STRING_DELIM]:      [/\"/],
  [TokenType.BUILT_IN]:          [/^(?:echo|cd|pwd|type|export|delete)$/],
  [TokenType.RESERVED_WORD]:     [/^(?:if|else)$/],
  [TokenType.OPERATOR]:          [/^(?:\|\||&&|!=|==|>=|<=|=|>|<)$/],
  [TokenType.PARENTHESIS_OPEN]:  [/^\($/],
  [TokenType.PARENTHESIS_CLOSE]: [/^\)$/],
  [TokenType.PIPE]:              [/^\|$/],
  [TokenType.FLOAT]:             [/^[+-]?(?:\d+\.\d+|\.\d+)$/],
  [TokenType.INT]:               [/^[+-]?\d+$/],
  [TokenType.FLAG]:              [/^--?[a-zA-Z][\w-]*(?:=[^\s|&;()<>]+)?$/],
  [TokenType.PATH]:              [/^(?:~|\.\.?)?(?:\/[\w.-]+)+\/?$|^(?:~|\.\.?|\/)\/?$|^(?:[\w.-]+\/)+[\w.-]*$|^\.\.?$/],
  [TokenType.WORD]:              [/^[a-z]+\d*$/i],
  [TokenType.NULL]:              [/^(?:NULL)$/],
  [TokenType.REFERENCE]:         [/^\$[A-Z_][A-Z0-9_]*$/],
  [TokenType.UNKNOWN]:           [/^[^\s]+/],
  [TokenType.EOF]:               []
} as const;

export type Token = {
    data: string 
    type: TokenType 
}

export let identifyToken = (value: string): TokenType => {
    const Entries = Object.entries(TokenPatterns) as [
        TokenType,
        readonly (string | RegExp)[]
    ][];

    for (const [type, patterns] of Entries) {
        for (const pattern of patterns) {
            const regex = typeof pattern === 'string'
            ? new RegExp(`^${pattern}$`)
            : pattern
            
            if (regex.test(value)) {
                return type
            }
        }
    }

    return TokenType.UNKNOWN
}
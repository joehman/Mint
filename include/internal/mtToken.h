
#ifndef mtToken_h
#define mtToken_h

#include "mtUtilities.h"

// Example usage:
// printf("Unexpected token " mtTokenFmt "\n", mtTokenArgs(token))
#define mtTokenFmt "%.*s"
#define mtTokenArgs(token) (int)(token).size, (token).string

#define TOKEN_TYPES(X)  \
    X(TokenType_Ignore) \
    X(TokenType_NullTerminator   ) \
    X(TokenType_EndOfStatement)    \
    X(TokenType_Identifier)    \
    X(TokenType_IntegerLiteral   ) \
    X(TokenType_DecimalLiteral  )  \
    X(TokenType_QuotationMark) \
    X(TokenType_String )   \
    X(TokenType_OperatorAssign        )    \
    X(TokenType_OperatorAddition      )    \
    X(TokenType_OperatorSubtraction   )    \
    X(TokenType_OperatorDivision      )    \
    X(TokenType_OperatorMultiplication)    \
    X(TokenType_OperatorGreaterThan)   \
    X(TokenType_OperatorLesserThan)    \
    X(TokenType_ExclamationMark)   \
    X(TokenType_LeftParentheses)   \
    X(TokenType_RightParentheses)  \
    X(TokenType_LeftBracket)   \
    X(TokenType_RightBracket)  \
    X(TokenType_Comma) \
    X(TokenType_FunctionKeyword)   \
    X(TokenType_EndKeyword)    \
    X(TokenType_IfKeyword) \
    X(TokenType_ImportKeyword)


#define X(type) type,
enum TokenType {
    TOKEN_TYPES(X)
};
#undef X

#define X(type) (#type),
static const char* tokenTypeStrings[] = {
    TOKEN_TYPES(X)
};
#undef X

struct Token {
    enum TokenType type;

    // WARNING!! not null-terminated.
    char* string;
    size_t size;

    int line;
};


// @brief Creates an empty token, with Token.string at NULL, and Token.size at 0
//
// @param token does not have to be declared in any way.
void mtCreateToken(struct Token* token);

// @brief Sets all Tokens to zero, eg. Token.string to NULL, and Token.size to 0
//
// @param tokens an an arrray of struct Token(s).
// @param tokenCount the length of struct Token* tokens.
void mtCreateTokens(struct Token* tokens, size_t tokenCount);

// @brief Removes all tokens in filterTokens from unFilteredTokens
//
// @param unFilteredTokens an array of tokens, created with mtCreateTokens()
// @param unFilteredTokenCount the number of elements in the unFilteredTokens array.
//
// @param filterTokens an array of tokens, created with mtCreateTokens(), of filterTokenCount length.
// @param filterTokensCount the number of elements in the filterTokens array.
void mtFilterTokens(struct Token* unFilteredTokens, size_t unFilteredTokenCount, const struct Token* filterTokens, size_t filterTokenCount);

// @brief Prints the string of a token
// 
// @param token a token created with mtCreateToken()
void mtPrintTokenString(struct Token token);

//@brief Prints the string of all tokens in an array
//
//@param tokens an array of tokens created with mtCreateTokens()
//@param tokenCount the number of tokens in the struct Token* tokens array.
void mtPrintTokenStrings(struct Token* tokens, size_t tokenCount);

//@brief Prints the type of a token as a number.
//
//@param token a token created with mtCreateToken()
void mtPrintTokenType(struct Token token);

//@brief Prints all the types of tokens as numbers.
//
//@param tokens An array of tokens created with mtCreateTokens()
void mtPrintTokenTypes(struct Token* tokens, size_t tokenCount);

//@brief Prints all the tokens and their types
//
//@param tokens An array of tokens created with mtCreateTokens()
void mtPrintTokens(struct Token* tokens, size_t tokenCount);

//@brief Creates a token with a string literal then returns it.
//
//@param string any string literal, no memory that may be freed.
struct Token mtCreateStringToken(const char* string);

// @brief Returns the number of tokens preceeding the null-terminator-token in an array of tokens.
//
// @param tokens is an array of struct Token(s) created with mtCreateTokens().
// @param tokenCount is the size of the struct Token* tokens array.
size_t mtGetTokenCount(struct Token* tokens, size_t tokenCount);

// @brief strcmp but for tokens. 
//
// @param t1 a token created with mtCreateToken()
// @param t2 a token created with mtCreateToken()
//
// @return the result of a strcmp() between t1 and t2
int mtTokenCmp(struct Token t1, struct Token t2);

//@brief Writes the token's string to str including a null terminator, up to stringSize
//
//@param token the token
//@param str a string with the capacity stringSize 
void mtGetTokenString(struct Token token, char* str, size_t stringSize);

#endif

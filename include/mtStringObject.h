
#ifndef mtStringObject_h
#define mtStringObject_h

#include "internal/mtToken.h"
#include "mtObject.h"

#define mtStringFmt "%.s"
#define mtStringArg(string) (string).len, (string).str

// len does not include the \0
// capacity does + extra 
struct mtString {
    size_t capacity;
    size_t len;
    char* str;
};

void mtStringSet(void* a, void* b);
void mtStringDestroy(void* a);

// concatenates two strings
void* mtStringAdd(void* a, void* b);
bool mtStringIsEqual(void* a, void* b);
char* mtStringStr(void* a);

struct mtString mtInterpretString(struct Token token);

static const struct Type mtStringType = {
    .name = "String",
    .size = sizeof(struct mtString),

    .set = &mtStringSet,
    .destroy = &mtStringDestroy,
    
    .add = &mtStringAdd,
    .str = &mtStringStr,

    .isEqual = &mtStringIsEqual,
};

#endif

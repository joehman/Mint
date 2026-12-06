#include <mtStringObject.h>

// set a to b
void mtStringSet(void* a, void* b)
{
    struct mtString* strA = a; 
    struct mtString* strB = b;

    if (strB->capacity > 0)
    {
        strA->capacity = strB->capacity;
        strA->len = strB->len;

        strA->str = realloc(strA->str, strA->capacity);
        memcpy(strA->str, strB->str, strA->capacity);
    } else {
        strA->len = 0;
    }
}

char* mtStringStr(void* a)
{
    struct mtString* strA = a;
    size_t len = strA->len;
    
    char* str = malloc(len+1);
    memcpy(str, strA->str, len);
    str[len] = '\0';
    return str;
}

struct mtString mtInterpretString(struct Token token)
{
    size_t len = token.size;
    size_t capacity = token.size;
    
    char* str = malloc(capacity);
    memcpy(str, token.string, len);
    
    return (struct mtString) {
        .capacity = capacity,
        .len = len,
        .str = str
    };
}

void mtStringDestroy(void* a)
{
    struct mtString* strA = a;

    if (strA->str && strA->capacity > 0)
    {
        free(strA->str);
    }
    strA->capacity = -1;
    strA->len = -1;
}

// todo : implement these
void* mtStringAdd(void* a, void* b) 
{ 
    struct mtString* strA = a; 
    struct mtString* strB = b; 

    struct mtString* strOut = malloc(sizeof(struct mtString));

    size_t newLen = strA->len + strB->len;
    strOut->len = newLen;
    strOut->capacity = newLen;
    
    strOut->str = malloc(strOut->capacity);
    memcpy(strOut->str, strA->str, strA->len);
    memcpy(&strOut->str[strA->len], strB->str, strB->len);

    return strOut; 
}

bool mtStringIsEqual(void* a, void* b) 
{
    struct mtString* strA = a; 
    struct mtString* strB = b; 

    if (strA->len != strB->len)
        return false;

    if (*strA->str == *strB->str && strncmp(strA->str, strB->str, strA->len) == 0)
        return true;

    return false;
}

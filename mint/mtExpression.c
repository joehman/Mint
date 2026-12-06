
#include "mtExpression.h"
#include "mtToken.h"

#include "mtFunction.h"
#include "mtInterpreterError.h"
#include "mtScope.h"

#include "mtNumberObject.h"
#include "mtStringObject.h"

#include <Mint.h>

#include "mtUtilities.h"

void interpretStatement(struct ASTNode* node, struct mtScope* scope)
{
    struct ASTNode* leftNode = node->children[0];
    struct ASTNode* rightNode = node->children[1];

    struct mtObject* left = interpretExpression(leftNode, scope);
    struct mtObject* right = interpretExpression(rightNode, scope);

    if (!right)
    {
        interpreterError(node, "Cannot assign with NULL Value!");
        return;
    }

    if (!left)
    {
        char* nodeStr = malloc(leftNode->token.size);
        mtGetTokenString(leftNode->token, nodeStr, leftNode->token.size);

        left = mtCreateObject(right->type);
        mtAddObjectToScope(scope, nodeStr, left);

        // mtAddObjectToScope will copy the string
        free(nodeStr);
    }

    left->type.set(left->data, right->data);

    mtDeleteObject(right);
}

struct mtObject* intepretInteger(struct ASTNode* node)
{
    if (node->token.type == TokenType_IntegerLiteral)
    {
        struct mtObject* out;
        out = mtCreateObject(mtNumberType);

        struct mtNumber num;
        num.type = INTEGER;
        num.integer = mtInterpretInteger(&node->token);
       
        out->type.set(out->data, &num);
	    return out;
    }
    return NULL;
}
struct mtObject* interpretDecimal(struct ASTNode* node)
{
    if (node->token.type == TokenType_DecimalLiteral)    
    {
        struct mtObject* out;
        out = mtCreateObject(mtNumberType);

        struct mtNumber num;
        num.type = DECIMAL;
        num.decimal = mtInterpretDecimal(&node->token);

        out->type.set(out->data, &num);
	    return out;
    }
    return NULL;
}

struct mtObject* interpretString(struct ASTNode* node)
{
    if (node->type != NodeType_String)
        return NULL;
    
    struct mtObject* out = mtCreateObject(mtStringType);
    
    struct mtString str = mtInterpretString(node->token);
    out->type.set(out->data, &str);
   
    return out;
}

struct mtObject* interpretIdentifier(struct ASTNode* node, struct mtScope* scope, bool* wasIdentifier)
{
    *wasIdentifier = false;
    if (node->token.type != TokenType_Identifier)
        return NULL;

    *wasIdentifier = true; 
    struct mtObject* out = NULL;
    
    char str[node->token.size];
    mtGetTokenString(node->token, (char*)&str, node->token.size); 
   
    out = mtGetObjectFromScope(scope, str); 
    return out;

}

// doesn't interpret identifiers 
struct mtObject* interpretLiterals(struct ASTNode* node, struct mtScope* scope)
{
#define Check(out, func)        \
        if ( (out = func) )     \
        {                       \
            return out;         \
        }                        
    
    struct mtObject* out = NULL;
    Check(out, intepretInteger(node));
    Check(out, interpretDecimal(node));
    Check(out, interpretString(node));

    return NULL;
}

struct mtObject* interpretExpression(struct ASTNode* node, struct mtScope* scope)
{
	if (node == NULL)
    {
        return NULL;
	}

    struct mtObject* out = NULL;
    if ( (out = interpretLiterals(node, scope)) )
    {
        return out;
    }

    bool wasFound = 0;
    out = interpretFunctionCall(node, scope, &wasFound);
    if (wasFound)
    {
        return out;
    }
    out = interpretIdentifier(node, scope, &wasFound);
    if (wasFound)    
    {
        return out;
    }

    struct mtObject* left = interpretExpression(node->children[0], scope);
    struct mtObject* right = interpretExpression(node->children[1], scope);

    if (!left)
    {
        interpreterError(node, "Left side of binary operator was NULL!"); 
        return NULL;
    }
    if (!right)
    {
        interpreterError(node, "Right side of binary operator was NULL!"); 
        return NULL;
    }

    if (strcmp(left->type.name, right->type.name) != 0)
    {
        interpreterError(node, "Performing operations between types '%s' and '%s' is not supported.",
                left->type.name, right->type.name);
        return NULL;
    }

    out = NULL;
    out = mtCreateObject(left->type);
    switch (node->token.type)
    {
        case TokenType_OperatorAddition:
            if (!left->type.add)
            {
                interpreterError(node, "Addition is not supported between '%s' and '%s'", 
                        left->type.name, right->type.name);
                break;
            }
            out->data = left->type.add(left->data, right->data); 
            break;
        case TokenType_OperatorSubtraction:
            if (!left->type.sub)
            {
                interpreterError(node, "Subtraction is not supported between '%s' and '%s'", 
                        left->type.name, right->type.name);
                break;
            }
            out->data = left->type.sub(left->data, right->data);
            break;
        case TokenType_OperatorMultiplication:
            if (!left->type.mul)
            {
                interpreterError(node, "Multiplication is not supported between '%s' and '%s'", 
                        left->type.name, right->type.name);
                break;
            }
            out->data = left->type.mul(left->data, right->data);
            break;
        case TokenType_OperatorDivision:
            if (!left->type.div)
            {
                interpreterError(node, "Division is not supported between '%s' and '%s'", 
                        left->type.name, right->type.name);
                break;
            }
            out->data = left->type.div(left->data, right->data);
            break;
        default:
            break;
    }


    return out;
}

// Evaluates a compiled formula: a byte stream of operators and constants run on a 64-entry integer stack.
enum FOGASTType_1407D3640
{
    AST_None = 0,
    AST_CallbackTable = 1,
    AST_Parenthesis_Open = 2,
    AST_Callback_Param_Separator = 3,
    AST_Callback_Param_UInt8 = 4,
    AST_Callback_Param_UInt16 = 5,
    AST_Callback_Param_UInt32 = 6,
    AST_Raw_Int8 = 7,
    AST_Raw_Int16 = 8,
    AST_Raw_Int32 = 9,
    AST_LessThan = 10,
    AST_GreaterThan = 11,
    AST_LessOrEqualThan = 12,
    AST_GreaterOrEqualThan = 13,
    AST_Equal = 14,
    AST_NotEqual = 15,
    AST_Addition = 16,
    AST_Substraction = 17,
    AST_Multipliction = 18,
    AST_Division = 19,
    AST_Modulo = 20,
    AST_Power = 21,
    AST_Negate = 22,
    AST_Ternary = 23,
};

typedef int (*CalcParamCallback_1407D3640)(unsigned char nContext, int nParam, void* pUserData);
typedef int (*CalcCallback_1407D3640)(unsigned char nContext, int nParam1, int nParam2, int nParam3, void* pUserData);

struct D2CalcCallbackInfoStrc_1407D3640
{
    CalcCallback_1407D3640 fpCallBack;      // 0x00
    int nParameters;                        // 0x08
};

struct Fog64IntStack_1407D3640
{
    static const int nCapacity = 64;
    int tData[nCapacity];
    int nSize;
};

static inline int IntStackPop(Fog64IntStack_1407D3640* pCalcStack)
{
    if (pCalcStack->nSize <= 0)
    {
        return 0;
    }
    return pCalcStack->tData[--pCalcStack->nSize];
}

static inline void IntStackPush(Fog64IntStack_1407D3640* pCalcStack, int nValue)
{
    if (pCalcStack->nSize < pCalcStack->nCapacity)
    {
        pCalcStack->tData[pCalcStack->nSize++] = nValue;
    }
}

// 0x00000001407D3640
int sub_00000001407D3640(unsigned char nContext, const unsigned char* pExpressionBuffer, int nExpressionBufferSize, CalcParamCallback_1407D3640 fpParamCallBack, D2CalcCallbackInfoStrc_1407D3640* pTableData, int nTableSize, void* pUserData)
{
    if (nExpressionBufferSize <= 0)
    {
        return 0;
    }

    const unsigned char* pPos = pExpressionBuffer;
    Fog64IntStack_1407D3640 tCalcStack;
    tCalcStack.nSize = 0;

    while (pPos - pExpressionBuffer < nExpressionBufferSize)
    {
        const unsigned char nAST = *pPos++;
        switch (nAST)
        {
        case AST_Callback_Param_UInt8:
            if (!fpParamCallBack || pPos - pExpressionBuffer >= nExpressionBufferSize)
                return 0;
            IntStackPush(&tCalcStack, fpParamCallBack(nContext, *(const unsigned char*)pPos, pUserData));
            pPos += sizeof(unsigned char);
            break;
        case AST_Callback_Param_UInt16:
            if (!fpParamCallBack || pPos - pExpressionBuffer >= nExpressionBufferSize)
                return 0;
            IntStackPush(&tCalcStack, fpParamCallBack(nContext, *(const short*)pPos, pUserData));
            pPos += sizeof(short);
            break;
        case AST_Callback_Param_UInt32:
            if (!fpParamCallBack || pPos - pExpressionBuffer >= nExpressionBufferSize)
                return 0;
            IntStackPush(&tCalcStack, fpParamCallBack(nContext, *(const int*)pPos, pUserData));
            pPos += sizeof(int);
            break;
        case AST_Raw_Int8:
            if (pPos - pExpressionBuffer >= nExpressionBufferSize)
                return 0;
            IntStackPush(&tCalcStack, *(const signed char*)pPos);
            pPos += sizeof(signed char);
            break;
        case AST_Raw_Int16:
            if (pPos - pExpressionBuffer >= nExpressionBufferSize)
                return 0;
            IntStackPush(&tCalcStack, *(const short*)pPos);
            pPos += sizeof(short);
            break;
        case AST_Raw_Int32:
            if (pPos - pExpressionBuffer >= nExpressionBufferSize)
                return 0;
            IntStackPush(&tCalcStack, *(const int*)pPos);
            pPos += sizeof(int);
            break;
        case AST_CallbackTable:
        {
            const int nTableIndex = *pPos++;
            if (nTableIndex >= nTableSize)
            {
                IntStackPush(&tCalcStack, 0);
            }
            else
            {
                const unsigned char nParameters = *pPos++;
                if (nParameters == 3)
                {
                    const int nParam3 = IntStackPop(&tCalcStack);
                    const int nParam2 = IntStackPop(&tCalcStack);
                    const int nParam1 = IntStackPop(&tCalcStack);
                    IntStackPush(&tCalcStack, pTableData[nTableIndex].fpCallBack(nContext, nParam1, nParam2, nParam3, pUserData));
                }
                else if (nParameters == 2)
                {
                    const int nParam2 = IntStackPop(&tCalcStack);
                    const int nParam1 = IntStackPop(&tCalcStack);
                    IntStackPush(&tCalcStack, pTableData[nTableIndex].fpCallBack(nContext, nParam1, nParam2, 0, pUserData));
                }
                else if (nParameters == 1)
                {
                    const int nParam1 = IntStackPop(&tCalcStack);
                    IntStackPush(&tCalcStack, pTableData[nTableIndex].fpCallBack(nContext, nParam1, 0, 0, pUserData));
                }
                else if (nParameters == 0)
                {
                    IntStackPush(&tCalcStack, pTableData[nTableIndex].fpCallBack(nContext, 0, 0, 0, pUserData));
                }
                else
                {
                    IntStackPush(&tCalcStack, 0);
                }
            }
            break;
        }
        case AST_Addition:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide + nRightHandSide);
            break;
        }
        case AST_Substraction:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide - nRightHandSide);
            break;
        }
        case AST_Multipliction:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide * nRightHandSide);
            break;
        }
        case AST_Division:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            if (nRightHandSide != 0)
                IntStackPush(&tCalcStack, nLeftHandSide / nRightHandSide);
            else
                IntStackPush(&tCalcStack, 0);
            break;
        }
        case AST_Modulo:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            if (nRightHandSide != 0)
                IntStackPush(&tCalcStack, nLeftHandSide % nRightHandSide);
            else
                IntStackPush(&tCalcStack, 0);
            break;
        }
        case AST_Negate:
            IntStackPush(&tCalcStack, -IntStackPop(&tCalcStack));
            break;
        case AST_Ternary:
        {
            const int nIfFalse = IntStackPop(&tCalcStack);
            const int nIfTrue = IntStackPop(&tCalcStack);
            const int nCondition = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nCondition ? nIfTrue : nIfFalse);
            break;
        }
        case AST_Power:
        {
            const int nExponent = IntStackPop(&tCalcStack);
            const int nBase = IntStackPop(&tCalcStack);
            int nResult = nBase;
            if (nExponent > 0)
            {
                for (int i = 1; i < nExponent; ++i)
                {
                    nResult *= nBase;
                }
            }
            else
            {
                nResult = 1;
            }
            IntStackPush(&tCalcStack, nResult);
            break;
        }
        case AST_LessThan:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide < nRightHandSide);
            break;
        }
        case AST_LessOrEqualThan:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide <= nRightHandSide);
            break;
        }
        case AST_GreaterThan:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide > nRightHandSide);
            break;
        }
        case AST_GreaterOrEqualThan:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide >= nRightHandSide);
            break;
        }
        case AST_Equal:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide == nRightHandSide);
            break;
        }
        case AST_NotEqual:
        {
            const int nRightHandSide = IntStackPop(&tCalcStack);
            const int nLeftHandSide = IntStackPop(&tCalcStack);
            IntStackPush(&tCalcStack, nLeftHandSide != nRightHandSide);
            break;
        }
        default:
            if (tCalcStack.nSize == 0)
                return 0;
            return IntStackPop(&tCalcStack);
        }
    }

    return 0;
}

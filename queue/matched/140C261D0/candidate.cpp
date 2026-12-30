extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

struct Direction_1405FC1C0
{
    unsigned int nCount;                    // 0x00
};
extern const Direction_1405FC1C0 g_00000001415CBD10[];   // 0x00000001415CBD10

struct RefCount_1400869B0;
struct SharedPtr_140C26350
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08
};

// What a sprite is drawn with, as far as its hash needs it.
struct CelContext_140C26350
{
    char pad00[8];
    unsigned char nFlags;                   // 0x08
    char pad09[3];
    int nUnitType;                          // 0x0C
    int nClass;                             // 0x10
    int nTileType;                          // 0x14
    int nToken;                             // 0x18
    int nMode;                              // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    const unsigned char* szFileName;        // 0x30
    char pad38[0x20];
    unsigned int nDirection;                // 0x58
    int nTileFlags;                         // 0x5C
};
struct Node_140C26350
{
    int nHash;                              // 0x00
    int nKind;                              // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int nDirection;                         // 0x1C
    SharedPtr_140C26350 tCel;               // 0x20
    void* p30;                              // 0x30
    Node_140C26350* pPrevious;              // 0x38
    Node_140C26350* pNext;                  // 0x40
};
struct CelFile_140C26520
{
    unsigned char nFlags;                   // 0x00
    char pad01[0x13];
    unsigned int nDirections;               // 0x14
};

__forceinline unsigned int GetFileDirection(unsigned int nDirection, unsigned int nDirections)
{
    unsigned long nLevel = 0;
    if (nDirections)
    {
        _BitScanForward(&nLevel, nDirections);
        ++nLevel;
    }
    return g_00000001415CBD10[nLevel * 64ull + nDirection].nCount;
}

// The verified body of the callee, with internal linkage: the original knew that the call leaves r11 alone.
// The direction a sprite is drawn in, in the steps that its kind is kept in; the step goes out through pStep.
// 0x0000000140C26520
static __declspec(noinline) int sub_0000000140C26520(const CelContext_140C26350* pContext, unsigned int* pStep, const CelFile_140C26520* pFile)
{
    unsigned int nDirection = 0;
    *pStep = 0;
    switch (pContext->nUnitType)
    {
    case 0:
        *pStep = 8;
        if (pContext->nTileType == 0 || pContext->nTileType == 17)
            *pStep = 1;
        else if (pContext->nTileFlags & 2)
            *pStep = 1;
        if (!(pFile->nFlags & 1))
            nDirection = GetFileDirection(pContext->nDirection, pFile->nDirections);
        break;
    case 1:
        if (!(pFile->nFlags & 1))
        {
            if (pFile->nDirections == 8)
                *pStep = 4;
            else
                *pStep = 1;
            nDirection = GetFileDirection(pContext->nDirection, pFile->nDirections);
        }
        break;
    default:
        *pStep = 1;
        if (pContext->nUnitType == 2)
        {
            nDirection = 0;
            break;
        }
        if (pContext->nUnitType == 6 && pContext->nFlags & 2 || pContext->nUnitType == 4 || pContext->nUnitType == 3)
        {
            if (pContext->nUnitType == 4)
            {
                nDirection = pContext->nDirection;
                break;
            }
            if (!(pFile->nFlags & 1))
                nDirection = GetFileDirection(pContext->nDirection, pFile->nDirections);
        }
    }
    if (*pStep == 0)
        return 0;
    return nDirection / *pStep;
}

unsigned int sub_0000000140B57440(const unsigned char* szText, int nFlags);   // 0x0000000140B57440
// iblis: differs this caller loads the whole register with the flags
extern Node_140C26350* g_0000000141E59BD0[0x2000];   // 0x0000000141E59BD0

__forceinline unsigned int GetHash(const CelContext_140C26350* pContext, const CelFile_140C26520* pDraw, int* pLocalDirection, int* pDirection, unsigned int* pDirections)
{
    const int nDirection = sub_0000000140C26520(pContext, pDirections, pDraw);
    *pLocalDirection = nDirection;
    *pDirection = nDirection;
    unsigned int nHash;
    if (pContext->nUnitType == 6 && pContext->nFlags & 2 || pContext->nUnitType == 3 || pContext->nUnitType == 4)
        nHash = sub_0000000140B57440(pContext->szFileName, 1) + nDirection;
    else
        nHash = pContext->nMode + pContext->n20 + pContext->n24 + pContext->n28 + pContext->n2C + nDirection;
    return (nHash ^ nHash >> 8 ^ nHash >> 16 ^ nHash >> 24) & 0x1FFF;
}

// Whether a node was drawn with the same animation data and direction.
__forceinline bool IsSame(const Node_140C26350* pNode, int nMode, int n20, int n24, int n28, int n2C)
{
    return nMode == pNode->n08 && n20 == pNode->n0C && n24 == pNode->n10 && n28 == pNode->n14 && n2C == pNode->n18;
}

// Looks a sprite up in the table of drawn sprites; hands out its direction and the number of directions.
// 0x0000000140C261D0
Node_140C26350* sub_0000000140C261D0(void* pTable, const CelContext_140C26350* pContext, int* pDirection, unsigned int* pDirections, const CelFile_140C26520* pDraw)
{
    int nDirection;
    const unsigned int nHash = GetHash(pContext, pDraw, &nDirection, pDirection, pDirections);
    Node_140C26350* pNode = g_0000000141E59BD0[nHash];
    const int nMode = pContext->nMode;
    const int n20 = pContext->n20;
    const int n24 = pContext->n24;
    const int n28 = pContext->n28;
    const int n2C = pContext->n2C;
    while (pNode)
    {
        if (pContext->nUnitType == 6 && pContext->nFlags & 2)
        {
            if (IsSame(pNode, nMode, n20, n24, n28, n2C) && pContext->nToken == pNode->nKind && nDirection == pNode->nDirection)
                return pNode;
        }
        else if (pContext->nUnitType == 4 || pContext->nUnitType == 3)
        {
            if (IsSame(pNode, nMode, n20, n24, n28, n2C) && pContext->nClass == pNode->nKind && nDirection == pNode->nDirection)
                return pNode;
        }
        else if (IsSame(pNode, nMode, n20, n24, n28, n2C) && nDirection == pNode->nDirection)
            return pNode;
        pNode = pNode->pNext;
    }
    return nullptr;
}

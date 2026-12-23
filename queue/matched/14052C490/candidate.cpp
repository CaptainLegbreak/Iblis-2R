// Adds the unit to the list unless the game's mode is neither the current one nor one of the eight listed, or
// the unit is already in the list; always returns true.
struct Game_14052C490
{
    char unk0x000[0x1F8];
    int nMode;                              // 0x1F8
};
struct Owner_14052C490
{
    char unk0x00[0x90];
    Game_14052C490* pGame;                  // 0x90
};
struct Unit_14052C490
{
    char unk0x00[0x18];
    Owner_14052C490* pOwner;                // 0x18
};
struct Array_1402CA6E0
{
    Unit_14052C490** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};
struct Context_14052C490
{
    int (*pModes)[8];                       // 0x00
    Array_1402CA6E0* pList;                  // 0x08
    const int* pMode;                       // 0x10
};

void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue);   // 0x00000001402CA6E0

template <class T, class V>
__forceinline T* Find_14052C490(T* pFirst, T* pLast, const V& value)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst == value)
            break;
    }
    return pFirst;
}

// 0x000000014052C490
int sub_000000014052C490(Unit_14052C490* pUnit, const Context_14052C490* pContext)
{
    Unit_14052C490* pSelf = pUnit;
    Array_1402CA6E0* pList = pContext->pList;
    const int nMode = pUnit->pOwner->pGame->nMode;
    int* pModes = *pContext->pModes;
    if (nMode != *pContext->pMode)
    {
        if (Find_14052C490(pModes, pModes + 8, nMode) == pModes + 8)
            return 1;
    }
    Unit_14052C490** pEnd = pList->pData + pList->nCount;
    if (Find_14052C490(pList->pData, pEnd, pSelf) == pEnd)
        sub_00000001402CA6E0(pList, *(void*const*)(&pSelf));
    return 1;
}

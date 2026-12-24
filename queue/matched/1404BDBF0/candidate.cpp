// Adds the unit to the list unless the game's mode is neither the current one nor one of the eight listed, or
// the unit is already in the list; always returns true.
struct Game_1404BDBF0
{
    char unk0x000[0x1F8];
    int nMode;                              // 0x1F8
};
struct Owner_1404BDBF0
{
    char unk0x00[0x90];
    Game_1404BDBF0* pGame;                  // 0x90
};
struct Unit_1404BDBF0
{
    char unk0x00[0x18];
    Owner_1404BDBF0* pOwner;                // 0x18
};
struct Array_1402811F0
{
    Unit_1404BDBF0** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};
struct Context_1404BDBF0
{
    int (*pModes)[8];                       // 0x00
    Array_1402811F0* pList;                  // 0x08
    const int* pMode;                       // 0x10
};

void sub_00000001402811F0(Array_1402811F0* pArray, void* const& pValue);   // 0x00000001402811F0

template <class T, class V>
__forceinline T* Find_1404BDBF0(T* pFirst, T* pLast, const V& value)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst == value)
            break;
    }
    return pFirst;
}

// 0x00000001404BDBF0
int sub_00000001404BDBF0(Unit_1404BDBF0* pUnit, const Context_1404BDBF0* pContext)
{
    Unit_1404BDBF0* pSelf = pUnit;
    Array_1402811F0* pList = pContext->pList;
    const int nMode = pUnit->pOwner->pGame->nMode;
    int* pModes = *pContext->pModes;
    if (nMode != *pContext->pMode)
    {
        if (Find_1404BDBF0(pModes, pModes + 8, nMode) == pModes + 8)
            return 1;
    }
    Unit_1404BDBF0** pEnd = pList->pData + pList->nCount;
    if (Find_1404BDBF0(pList->pData, pEnd, pSelf) == pEnd)
        sub_00000001402811F0(pList, *(void*const*)(&pSelf));
    return 1;
}

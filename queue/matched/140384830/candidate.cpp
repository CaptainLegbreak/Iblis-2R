struct Array_000000014009C390
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x124 - 0xC];
    unsigned int dwFlags;                   // 0x124
};
struct D2GameStrc
{
    char unk0x00000[0x176D8];
    Array_000000014009C390 tUnitIds;        // 0x176D8
};

void sub_000000014009C760(Array_000000014009C390* pThis, unsigned long long nRequired);   // 0x000000014009C760

inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline void PushBack(Array_000000014009C390* pArray, int nItem)
{
    int* pData = pArray->pData; const long long nIndex = &nItem - pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014009C760(pArray, pArray->nCapacity + 1);
    int* pNew = pArray->pData + pArray->nCount;
    if (static_cast<unsigned long long>(nIndex) < pArray->nCount)
        *pNew = pArray->pData[nIndex];
    else
        *pNew = nItem;
    ++pArray->nCount;
}

// Remembers a unit in one of the game's lists of unit ids and marks it.
// 0x0000000140384830
void sub_0000000140384830(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Array_000000014009C390* pArray = &pGame->tUnitIds;
    PushBack(pArray, UNITS_GetUnitId(pUnit));
    if (pUnit)
        pUnit->dwFlags |= 0x4020000;
}

typedef unsigned long long Size;
struct Value_88AEA0;
struct Map_88AEA0;
Value_88AEA0* sub_000000014088AEA0(Map_88AEA0* self, const int* key);   // 0x000000014088AEA0

struct Array_14051DA60
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014051D590(Array_14051DA60* pArray, unsigned long long nCapacity);   // 0x000000014051D590

struct Range_140982750
{
    void** pFirst;                  // 0x00
    void** pLast;                   // 0x08
};

struct Key_140982750
{
    int nId;
};

struct Owner_140982750
{
    unsigned char pad00[0x50];
    unsigned char tMap[0x20];       // 0x50 (a Map_88AEA0)
};

// Appends a pointer, growing the array when full; a value inside the array is read again after the move.
inline void PushBack_140982750(Array_14051DA60* pArray, void* const& pValue)
{
    long long nIndex = &pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014051D590(pArray, pArray->nCapacity + 1);
    void** pEnd = pArray->pData + pArray->nCount;
    if ((unsigned long long)nIndex < pArray->nCount)
        *pEnd = pArray->pData[nIndex];
    else
        *pEnd = pValue;
    ++pArray->nCount;
}

// Appends the range's pointers to the list stored under key 13 in the owner's map.
// 0x0000000140982750
Owner_140982750* sub_0000000140982750(Owner_140982750* pThis, Key_140982750 tKey, const Range_140982750* pRange)
{
    void** pLast = pRange->pLast;
    void** pFirst = pRange->pFirst;
    tKey.nId = 13;
    Array_14051DA60* pList = reinterpret_cast<Array_14051DA60*>(
        sub_000000014088AEA0(reinterpret_cast<Map_88AEA0*>(pThis->tMap), &tKey.nId));
    for (void** p = pFirst; p != pLast; ++p)
        PushBack_140982750(pList, *p);
    return pThis;
}

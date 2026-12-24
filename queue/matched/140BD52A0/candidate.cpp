struct Array_1407E04D0;
void** sub_00000001407E04D0(Array_1407E04D0* pArray, void** pFirst, void** pLast);   // 0x00000001407E04D0

struct Array_1407E3E50
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014081A580(Array_1407E3E50* pArray, unsigned long long nCapacity);   // 0x000000014081A580

// Removes every copy of pValue (std::remove), then erases the tail.
static inline void RemoveValue_140BD52A0(Array_1407E3E50* pArray, void* pValue)
{
    void** pEnd = pArray->pData + pArray->nCount;
    void** pRead = pArray->pData;
    for (; pRead != pEnd; ++pRead)
    {
        if (*pRead == pValue)
            break;
    }
    void** pWrite = pRead;
    if (pRead != pEnd)
    {
        for (; pRead != pEnd; ++pRead)
        {
            if (*pRead != pValue)
                *pWrite++ = *pRead;
        }
    }
    sub_00000001407E04D0((Array_1407E04D0*)pArray, pWrite, pEnd);
}

static inline void PushBack_140BD52A0(Array_1407E3E50* pArray, void* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014081A580(pArray, pArray->nCapacity + 1);
    pArray->pData[pArray->nCount] = pValue;
    ++pArray->nCount;
}

struct Object_140BD52A0
{
    char pad[0x4C2D8];
    Array_1407E3E50 tIds;                       // 0x4C2D8
};

// Takes the id out of the list, then adds it back at the end when bAdd is set; ids from 1000 up are ignored.
// 0x140BD52A0
void sub_0000000140BD52A0(Object_140BD52A0* pThis, unsigned long long nId, bool bAdd)
{
    if (nId >= 1000)
        return;
    RemoveValue_140BD52A0(&pThis->tIds, (void*)nId);
    if (bAdd)
        PushBack_140BD52A0(&pThis->tIds, (void*)nId);
}

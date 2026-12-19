struct Array_140851680;
void** sub_0000000140851680(Array_140851680* pArray, void** pFirst, void** pLast);   // 0x0000000140851680

struct Array_140855000
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014088B980(Array_140855000* pArray, unsigned long long nCapacity);   // 0x000000014088B980

// Removes every copy of pValue (std::remove), then erases the tail.
static inline void RemoveValue_140C50620(Array_140855000* pArray, void* pValue)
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
    sub_0000000140851680((Array_140851680*)pArray, pWrite, pEnd);
}

static inline void PushBack_140C50620(Array_140855000* pArray, void* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014088B980(pArray, pArray->nCapacity + 1);
    pArray->pData[pArray->nCount] = pValue;
    ++pArray->nCount;
}

struct Object_140C50620
{
    char pad[0x530E8];
    Array_140855000 tIds;                       // 0x530E8
};

// Takes the id out of the list, then adds it back at the end when bAdd is set; ids from 0x8BE up are ignored.
// 0x0000000140C50620
void sub_0000000140C50620(Object_140C50620* pThis, unsigned long long nId, bool bAdd)
{
    if (nId >= 0x8BE)
        return;
    RemoveValue_140C50620(&pThis->tIds, (void*)nId);
    if (bAdd)
        PushBack_140C50620(&pThis->tIds, (void*)nId);
}

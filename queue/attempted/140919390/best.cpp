struct GlobalAllocator_140919390
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Span_140919390
{
    void** pData;                   // 0x00
    unsigned long long nCount;      // 0x08
};

struct SmallArray_140919390
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    void* aInline[4];                       // 0x18
};

// Builds the array from a span of pointers: inline storage for up to four, a heap block beyond that.
// 0x0000000140919390
SmallArray_140919390* sub_0000000140919390(SmallArray_140919390* pThis, const Span_140919390& tSource)
{
    pThis->nCount = 0;
    pThis->pData = pThis->aInline;
    pThis->nCapacity = 4;
    pThis->bInline = 1;
    void** pFirst = tSource.pData;
    void** pLast = &pFirst[tSource.nCount];
    unsigned long long n = pLast - pFirst;
    if (n)
    {
        if (n > 4)
        {
            unsigned long long nBytes = n * sizeof(void*);
            void** pNew;
            if (!nBytes)
                pNew = nullptr;
            else
                pNew = static_cast<void**>(reinterpret_cast<GlobalAllocator_140919390*>(&g_0000000141D0CEA0)->Allocate(nBytes, 4));
            pThis->pData = pNew;
            pThis->nCapacity = n;
            pThis->bInline = 0;
        }
        void** pOut = pThis->pData;
        for (void** p = pFirst; p != pLast; ++p, ++pOut)
            *pOut = *p;
        pThis->nCount = n;
    }
    return pThis;
}

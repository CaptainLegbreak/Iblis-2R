extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct CmdQueueImpl_140A39500
{
    char pad00[0x28];
    void* tLock;                            // 0x28
    __declspec(noalias) ErrorInfo_0000000140A31210 sub_0000000140A39500();   // 0x0000000140A39500
};

template <class T>
inline const T& Min(const T& a, const T& b)
{
    return b < a ? b : a;
}

struct StreamPage;
struct Arena
{
    char prefix[0xF0];
    int nHeapType;                          // 0xF0
    char padF4[4];
    unsigned stride;                        // 0xF8
};
struct StreamPage
{
    StreamPage* pNext;                      // 0x00
    Arena* pOwner;                          // 0x08
    unsigned long long nCpuStart;           // 0x10
    void* pCpuEntry;                        // 0x18
    unsigned long long nGpuStart;           // 0x20
    void* pGpuEntry;                        // 0x28
    unsigned long long nPad30;
    unsigned long long nPad38;
    unsigned nIndex;                        // 0x40
    unsigned nSize;                         // 0x44
    unsigned nUsed;                         // 0x48

    bool Fits(unsigned nCount) const { return GetFree() >= nCount; }
    unsigned GetFree() const { return nSize - nUsed; }
    unsigned GetNextIndex() const { return nUsed + nIndex; }
};
__declspec(noalias) StreamPage* sub_0000000140A20CF0(Arena* self, unsigned nSize);   // 0x0000000140A20CF0

// A run of descriptors in a page: its CPU and GPU addresses.
struct Handles_140A39CA0
{
    unsigned long long nCpu;
    unsigned long long nGpu;
};

// Hands out descriptors from the current page and keeps the full pages in a list.
struct DescriptorStream_140A39CA0
{
    void* pUnk00;
    StreamPage* pFull;                      // 0x08
    StreamPage* pPage;                      // 0x10
    Arena* pArena;                          // 0x18

    __forceinline StreamPage* GetPage(unsigned nCount)
    {
        StreamPage* p = pPage;
        if (p && p->nSize - p->nUsed < nCount)
        {
            p->pNext = pFull;
            pFull = p;
            pPage = nullptr;
        }
        if (!pPage)
            pPage = sub_0000000140A20CF0(pArena, nCount);
        return pPage;
    }
    __forceinline bool Reserve(unsigned nCount)
    {
        GetPage(nCount);
        { if (!(pPage)) return false; return pPage->Fits(nCount); }
    }
    __forceinline void Take2(StreamPage* p, unsigned nCount, unsigned long long& nCpu, unsigned long long& nGpu)
    {
        unsigned nOffset = p->nUsed;
        unsigned nStart = nOffset * pArena->stride;
        nGpu = p->nGpuStart + nStart;
        nCpu = p->nCpuStart + nStart;
        p->nUsed = nOffset + nCount;
    }
    Handles_140A39CA0 Take(StreamPage* p, unsigned nCount)
    {
        unsigned nOffset = p->nUsed;
        p->nUsed = nOffset + nCount;
        Handles_140A39CA0 t;
        t.nCpu = p->nCpuStart + nOffset * pArena->stride;
        t.nGpu = p->nGpuStart + nOffset * pArena->stride;
        return t;
    }
};

struct RootParameter_140A39CA0
{
    unsigned char nUnk00;
    unsigned char nType;                    // 0x01, 3: samplers
};
struct Table_140A39CA0
{
    RootParameter_140A39CA0* pParameter;    // 0x00
    int nUnk08;
    unsigned nCount;                        // 0x0C
    unsigned nFirst;                        // 0x10
    bool bRanged;                           // 0x14
};
struct Range_140A39CA0
{
    unsigned nFirst;
    unsigned nCount;
};

struct IDevice_140A39CA0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68(); virtual void Slot70(); virtual void Slot78();
    virtual void Slot80(); virtual void Slot88(); virtual void Slot90(); virtual void Slot98();
    virtual void SlotA0(); virtual void SlotA8(); virtual void SlotB0();
    virtual void CopyDescriptors(unsigned nDestRanges, const unsigned long long* pDestStarts, const unsigned* pDestSizes,
                                 unsigned nSrcRanges, const unsigned long long* pSrcStarts, const unsigned* pSrcSizes, int nHeapType);   // 0xB8
};
struct DeviceOwner_140A39CA0
{
    char pad00[0x68];
    IDevice_140A39CA0* pDevice;             // 0x68
};
struct C_140A3A68C;
__declspec(noalias) void sub_0000000140A3A68C(C_140A3A68C* pList, unsigned iParameter, unsigned long long nTable);   // 0x0000000140A3A68C
// iblis: differs the verified definition is a virtual call thunk, which passes these arguments on

struct Context_140A39CA0
{
    char pad00[0x28];
    DeviceOwner_140A39CA0* pOwner;          // 0x28
    C_140A3A68C* pCommandList;              // 0x30
    char pad38[0x360];
    CmdQueueImpl_140A39500* pQueue;         // 0x398
};

struct Binder_140A39CA0
{
    char pad00[0x20];
    DescriptorStream_140A39CA0* pSamplers;  // 0x20
    DescriptorStream_140A39CA0* pViews;     // 0x28
    Table_140A39CA0* pTables;               // 0x30
    void* pUnk38;
    unsigned long long* pHandles;           // 0x40
    char pad48[0x20];
    Range_140A39CA0* pRanges;               // 0x68

    void sub_0000000140A39CA0(Context_140A39CA0* pContext, unsigned iTable);
};

__forceinline bool CanFit(DescriptorStream_140A39CA0* pStream, unsigned nCount, unsigned nFirst) { if (!pStream->Reserve(nCount)) return false; return nFirst <= pStream->pPage->GetNextIndex(); }
// Copies a table's descriptors into the shader-visible heap and binds them.
// 0x0000000140A39CA0
void Binder_140A39CA0::sub_0000000140A39CA0(Context_140A39CA0* pContext, unsigned iTable)
{ Context_140A39CA0*& l_pContext = pContext;
    struct W_pTable_1 { Table_140A39CA0* v; }; W_pTable_1 w_pTable; w_pTable.v = &pTables[iTable]; Table_140A39CA0* pTable = w_pTable.v;
    DescriptorStream_140A39CA0* pStream = pTable->pParameter->nType >= 3 ? pSamplers : pViews;
    Arena* pArena = pStream->pArena;
    unsigned nBase = 0;
    unsigned nCount = pTable->nCount;
    if (pTable->bRanged)
    {
        Range_140A39CA0* pRange = &pRanges[iTable];
        if (!pRange->nCount)
            return;
bool bDirect = false;
 if (pStream->Reserve(pRange->nCount)) { if (pRange->nFirst <= pStream->pPage->GetNextIndex()) {
            nCount = pRange->nCount;
            nBase = pRange->nFirst;
 bDirect = true; } }
 if (!bDirect) { if (pStream->Reserve(pRange->nCount + pRange->nFirst)) {
nBase = Min(pStream->pPage->GetNextIndex(), pRange->nFirst);
 nCount = pRange->nFirst - nBase + pRange->nCount;
} }
 }
    struct W_nTried_4 { long long v; }; W_nTried_4 w_nTried; w_nTried.v = 0;
    for (;;)
    {
        if (pStream->Reserve(nCount))
        {
            StreamPage* pPage = pStream->pPage;
            unsigned nOffset = pPage->nUsed;
            unsigned long long nStart = nOffset * pStream->pArena->stride;
            unsigned long long nGpu = pPage->nGpuStart + nStart;
            struct W_nDest_9 { unsigned long long v; }; W_nDest_9 w_nDest; w_nDest.v = pPage->nCpuStart + nStart;
            const unsigned long long* pSource = &pHandles[nBase + pTable->nFirst];
            nGpu -= nBase * pArena->stride;
            pPage->nUsed = nOffset + nCount;
            unsigned nCopied = nCount;
            l_pContext->pOwner->pDevice->CopyDescriptors(1, &w_nDest.v, &nCopied, nCount, pSource, nullptr, pArena->nHeapType);
            sub_0000000140A3A68C(l_pContext->pCommandList, iTable, nGpu);
            return;
        }
        if (w_nTried.v)
            return;
        CmdQueueImpl_140A39500* pQueue = l_pContext->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        pQueue->sub_0000000140A39500();
        ReleaseSRWLockExclusive(&pQueue->tLock);
        w_nTried.v = 1;
    }
}

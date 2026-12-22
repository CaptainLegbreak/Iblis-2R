extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

// One registered binding: the owner's id, the slot it holds, and whether the slot is held back.
struct Binding_140984A00
{
    int nOwner;                             // 0x00
    unsigned int nSlot;                     // 0x04
    int nUnk08;                             // 0x08
    unsigned char nUnk0C;                   // 0x0C
    bool bHeld;                             // 0x0D
    unsigned char aUnk0E[2];                // 0x0E
};

struct BindingArray_140984A00
{
    Binding_140984A00* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Binding_140984A00* begin() { return pData; }
    Binding_140984A00* end() { return pData + nCount; }
    void erase(Binding_140984A00* pFirst, Binding_140984A00* pLast)
    {
        unsigned long long nBytes = (end() - pLast) * sizeof(Binding_140984A00);
        memcpy(pFirst, pLast, nBytes);
        nCount = (Binding_140984A00*)((char*)pFirst + nBytes) - pData;
    }
};

// A table of 1024 slots: a bit per free slot, the key that holds each slot, and the bindings on them.
struct SlotTable_140984A00
{
    char unk0x00[8];
    void* pLock;                            // 0x00008
    char unk0x10[0x1C000];
    unsigned long long aFree[16];           // 0x1C010
    int aKeys[1024];                        // 0x1C090
    BindingArray_140984A00 bindings;        // 0x1D090
    char unk0x1D0A0[0x4008];
    unsigned int nLowestFree;               // 0x210A8
};

static __forceinline Binding_140984A00* RemoveOwner_140984A00(Binding_140984A00* pFirst, Binding_140984A00* pLast, int nOwner)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nOwner == nOwner)
        {
            Binding_140984A00* p = pFirst;
            while (++p != pLast)
            {
                if (p->nOwner != nOwner)
                    *pFirst++ = *p;
            }
            return pFirst;
        }
    }
    return pLast;
}

// Releases a slot held by nKey (removing nOwner's bindings on it), or sets whether the slot is held back.
// 0x0000000140984A00
void sub_0000000140984A00(SlotTable_140984A00* pThis, unsigned int nSlot, int nOwner, int nKey, bool bHeld, bool bRelease)
{
    if (nSlot == 0xFFFFFFFF)
        return;
    unsigned long long nBit = nSlot;
    if (pThis->aKeys[nSlot] == -1 || pThis->aKeys[nSlot] != nKey)
        return;
    if (bRelease)
    {
        AcquireSRWLockExclusive(&pThis->pLock);
        Binding_140984A00* pLast = pThis->bindings.end();
        Binding_140984A00* pFirst = RemoveOwner_140984A00(pThis->bindings.begin(), pLast, nOwner);
        if (pFirst != pLast)
            pThis->bindings.erase(pFirst, pLast);
        pThis->aFree[nBit >> 6] &= ~(1ull << (nBit & 0x3F));
        pThis->aKeys[nSlot] = -1;
        if (nSlot < pThis->nLowestFree)
            pThis->nLowestFree = nSlot;
    }
    else
    {
        AcquireSRWLockExclusive(&pThis->pLock);
        Binding_140984A00* pEnd = pThis->bindings.end();
        for (Binding_140984A00* p = pThis->bindings.begin(); p != pEnd; ++p)
        {
            if (p->nSlot == nSlot)
            {
                p->bHeld = bHeld;
                break;
            }
        }
        unsigned long long nIndex = nBit >> 6;
        unsigned long long nMask = 1ull << (nBit & 0x3F);
        unsigned long long nWord = pThis->aFree[nIndex];
        if (!bHeld)
            nWord |= nMask;
        else
            nWord &= ~nMask;
        pThis->aFree[nIndex] = nWord;
    }
    ReleaseSRWLockExclusive(&pThis->pLock);
}

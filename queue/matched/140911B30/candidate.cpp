extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

// One registered binding: the owner's id, the slot it holds, and whether the slot is held back.
struct Binding_140911B30
{
    int nOwner;                             // 0x00
    unsigned int nSlot;                     // 0x04
    int nUnk08;                             // 0x08
    unsigned char nUnk0C;                   // 0x0C
    bool bHeld;                             // 0x0D
    unsigned char aUnk0E[2];                // 0x0E
};

struct BindingArray_140911B30
{
    Binding_140911B30* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Binding_140911B30* begin() { return pData; }
    Binding_140911B30* end() { return pData + nCount; }
    void erase(Binding_140911B30* pFirst, Binding_140911B30* pLast)
    {
        unsigned long long nBytes = (end() - pLast) * sizeof(Binding_140911B30);
        memcpy(pFirst, pLast, nBytes);
        nCount = (Binding_140911B30*)((char*)pFirst + nBytes) - pData;
    }
};

// A table of 1024 slots: a bit per free slot, the key that holds each slot, and the bindings on them.
struct SlotTable_140911B30
{
    char unk0x00[8];
    void* pLock;                            // 0x00008
    char unk0x10[0xC000];
    unsigned long long aFree[16];           // 0x0C010
    int aKeys[1024];                        // 0x0C090
    BindingArray_140911B30 bindings;        // 0x0D090
    char unk0xD0A0[0x4008];
    unsigned int nLowestFree;               // 0x110A8
};

static __forceinline Binding_140911B30* RemoveOwner_140911B30(Binding_140911B30* pFirst, Binding_140911B30* pLast, int nOwner)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nOwner == nOwner)
        {
            Binding_140911B30* p = pFirst;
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
// 0x0000000140911B30
void sub_0000000140911B30(SlotTable_140911B30* pThis, unsigned int nSlot, int nOwner, int nKey, bool bHeld, bool bRelease)
{
    if (nSlot == 0xFFFFFFFF)
        return;
    unsigned long long nBit = nSlot;
    if (pThis->aKeys[nSlot] == -1 || pThis->aKeys[nSlot] != nKey)
        return;
    if (bRelease)
    {
        AcquireSRWLockExclusive(&pThis->pLock);
        Binding_140911B30* pLast = pThis->bindings.end();
        Binding_140911B30* pFirst = RemoveOwner_140911B30(pThis->bindings.begin(), pLast, nOwner);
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
        Binding_140911B30* pEnd = pThis->bindings.end();
        for (Binding_140911B30* p = pThis->bindings.begin(); p != pEnd; ++p)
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

struct IAllocator_140906FD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Held_14005FCE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

// A tagged small-buffer slot: the held object is inline, or on the heap when bit 0 is set.
struct Function_140061370
{
    Tagged14005F1C0 tTagged;      // 0x00

    ~Function_140061370()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Entry_140907340
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    Function_140061370 tCallback;       // 0x10
    char pad18[0x38 - 0x18];
};

struct Array_0000000140907130
{
    Entry_140907340* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned
};

void* sub_0000000140907130(Array_0000000140907130* pThis, unsigned long long nRequired);   // 0x0000000140907130
Entry_140907340* sub_0000000140907340(Entry_140907340* pFirst, Entry_140907340* pLast, Entry_140907340* pDest);   // 0x0000000140907340

// Grows the array of 56-byte elements to hold at least nCount: moves them into new storage, destroys the old ones
// (their callbacks) and frees the old storage when it was owned.
// 0x0000000140906FD0
void sub_0000000140906FD0(Array_0000000140907130* pThis, unsigned long long nCount)
{
    if (nCount <= (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF))
        return;
    void* pNew = sub_0000000140907130(pThis, nCount);
    sub_0000000140907340(pThis->pData, pThis->pData + pThis->nCount, (Entry_140907340*)pNew);
    Entry_140907340* pEnd = pThis->pData + pThis->nCount;
    for (Entry_140907340* p = pThis->pData; p != pEnd; ++p)
        p->tCallback.~Function_140061370();
    if ((long long)pThis->nCapacity >= 0 && pThis->pData)
        reinterpret_cast<IAllocator_140906FD0*>(&g_0000000141C1DCD0)->Free(pThis->pData);
    pThis->pData = static_cast<Entry_140907340*>(pNew);
    pThis->nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFF;
}

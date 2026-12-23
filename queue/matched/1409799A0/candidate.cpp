struct IAllocator_1409799A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held_140064BE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

// A tagged small-buffer slot: the held object is inline, or on the heap when bit 0 is set.
struct Function_140066270
{
    Tagged14005F1C0 tTagged;      // 0x00

    ~Function_140066270()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Entry_140979D80
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    Function_140066270 tCallback;       // 0x10
    char pad18[0x38 - 0x18];
};

struct Array_0000000140979B00
{
    Entry_140979D80* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned
};

void* sub_0000000140979B00(Array_0000000140979B00* pThis, unsigned long long nRequired);   // 0x0000000140979B00
Entry_140979D80* sub_0000000140979D80(Entry_140979D80* pFirst, Entry_140979D80* pLast, Entry_140979D80* pDest);   // 0x0000000140979D80

// Grows the array of 56-byte elements to hold at least nCount: moves them into new storage, destroys the old ones
// (their callbacks) and frees the old storage when it was owned.
// 0x00000001409799A0
void sub_00000001409799A0(Array_0000000140979B00* pThis, unsigned long long nCount)
{
    if (nCount <= (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF))
        return;
    void* pNew = sub_0000000140979B00(pThis, nCount);
    sub_0000000140979D80(pThis->pData, pThis->pData + pThis->nCount, (Entry_140979D80*)pNew);
    Entry_140979D80* pEnd = pThis->pData + pThis->nCount;
    for (Entry_140979D80* p = pThis->pData; p != pEnd; ++p)
        p->tCallback.~Function_140066270();
    if ((long long)pThis->nCapacity >= 0 && pThis->pData)
        reinterpret_cast<IAllocator_1409799A0*>(&g_0000000141D0CEA0)->Free(pThis->pData);
    pThis->pData = static_cast<Entry_140979D80*>(pNew);
    pThis->nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFF;
}

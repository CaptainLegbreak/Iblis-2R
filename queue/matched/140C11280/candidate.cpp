extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Entry_140C11280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    unsigned char pad8[0x78];
    int nState;                         // 0x80
    unsigned char pad84[0x4];
};
struct Array_140C11280
{
    Entry_140C11280* pData;
    unsigned long long nCount;
    Entry_140C11280* begin() { return pData; }
    Entry_140C11280* end() { return pData + nCount; }
};
struct Owner_140C11280
{
    void* pUnknown;                     // 0x000
    Array_140C11280 entries;            // 0x008
    unsigned char pad18[0x90];
    unsigned long long nNext;           // 0xa8
    unsigned long long nb0;            // 0xb0
    void* pLock;                        // 0xb8
    bool bActive;                       // 0xc0
};

// Under the lock: clears the cursor and the active flag, then resets every entry.
// 0x0000000140C11280
void sub_0000000140C11280(Owner_140C11280* pThis)
{
    AcquireSRWLockExclusive(&pThis->pLock);
    pThis->nNext = 0;
    pThis->nb0 = 0;
    pThis->bActive = false;
    for (Entry_140C11280& e : pThis->entries)
    {
        e.nState = 0;
        e.Reset();
    }
    ReleaseSRWLockExclusive(&pThis->pLock);
}

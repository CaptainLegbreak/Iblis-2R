extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Entry_140C8CBB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    unsigned char pad8[0x78];
    int nState;                         // 0x80
    unsigned char pad84[0x4];
};
struct Array_140C8CBB0
{
    Entry_140C8CBB0* pData;
    unsigned long long nCount;
    Entry_140C8CBB0* begin() { return pData; }
    Entry_140C8CBB0* end() { return pData + nCount; }
};
struct Owner_140C8CBB0
{
    void* pUnknown;                     // 0x000
    Array_140C8CBB0 entries;            // 0x008
    unsigned char pad18[0x90];
    unsigned long long nNext;           // 0xa8
    unsigned long long nb0;            // 0xb0
    void* pLock;                        // 0xb8
    bool bActive;                       // 0xc0
};

// Under the lock: clears the cursor and the active flag, then resets every entry.
// 0x0000000140C8CBB0
void sub_0000000140C8CBB0(Owner_140C8CBB0* pThis)
{
    AcquireSRWLockExclusive(&pThis->pLock);
    pThis->nNext = 0;
    pThis->nb0 = 0;
    pThis->bActive = false;
    for (Entry_140C8CBB0& e : pThis->entries)
    {
        e.nState = 0;
        e.Reset();
    }
    ReleaseSRWLockExclusive(&pThis->pLock);
}

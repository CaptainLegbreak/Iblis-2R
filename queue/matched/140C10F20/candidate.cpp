extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Entry_140C10F20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    unsigned char pad8[0x80];
    int nState;                         // 0x88
    unsigned char pad8C[0x4];
};
struct Array_140C10F20
{
    Entry_140C10F20* pData;
    unsigned long long nCount;
    Entry_140C10F20* begin() { return pData; }
    Entry_140C10F20* end() { return pData + nCount; }
};
struct Owner_140C10F20
{
    void* pUnknown;                     // 0x000
    Array_140C10F20 entries;            // 0x008
    unsigned char pad18[0x98];
    unsigned long long nNext;           // 0xb0
    unsigned long long nb8;            // 0xb8
    void* pLock;                        // 0xc0
    bool bActive;                       // 0xc8
};

// Under the lock: clears the cursor and the active flag, then resets every entry.
// 0x0000000140C10F20
void sub_0000000140C10F20(Owner_140C10F20* pThis)
{
    AcquireSRWLockExclusive(&pThis->pLock);
    pThis->nNext = 0;
    pThis->nb8 = 0;
    pThis->bActive = false;
    for (Entry_140C10F20& e : pThis->entries)
    {
        e.nState = 0;
        e.Reset();
    }
    ReleaseSRWLockExclusive(&pThis->pLock);
}

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Entry_140C0AF60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    unsigned char pad8[0xa0];
    int nState;                         // 0xa8
    unsigned char padAC[4];
};
struct Array_140C0AF60
{
    Entry_140C0AF60* pData;
    unsigned long long nCount;
    Entry_140C0AF60* begin() { return pData; }
    Entry_140C0AF60* end() { return pData + nCount; }
};
struct Owner_140C0AF60
{
    void* pUnknown;                     // 0x000
    Array_140C0AF60 entries;            // 0x008
    unsigned char pad18[0x6e8];
    unsigned long long nNext;           // 0x700
    unsigned long long n708;            // 0x708
    void* pLock;                        // 0x710
    bool bActive;                       // 0x718
};

// Under the lock: clears the cursor and the active flag, then resets every entry.
// 0x0000000140C0AF60
void sub_0000000140C0AF60(Owner_140C0AF60* pThis)
{
    AcquireSRWLockExclusive(&pThis->pLock);
    pThis->nNext = 0;
    pThis->n708 = 0;
    pThis->bActive = false;
    for (Entry_140C0AF60& e : pThis->entries)
    {
        e.nState = 0;
        e.Reset();
    }
    ReleaseSRWLockExclusive(&pThis->pLock);
}

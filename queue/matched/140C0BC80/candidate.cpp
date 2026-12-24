extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Entry_140C0BC80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    unsigned char pad8[0xa0];
    int nState;                         // 0xa8
    unsigned char padAC[0x4];
};
struct Array_140C0BC80
{
    Entry_140C0BC80* pData;
    unsigned long long nCount;
    Entry_140C0BC80* begin() { return pData; }
    Entry_140C0BC80* end() { return pData + nCount; }
};
struct Owner_140C0BC80
{
    void* pUnknown;                     // 0x000
    Array_140C0BC80 entries;            // 0x008
    unsigned char pad18[0xb8];
    unsigned long long nNext;           // 0xd0
    unsigned long long nd8;            // 0xd8
    void* pLock;                        // 0xe0
    bool bActive;                       // 0xe8
};

// Under the lock: clears the cursor and the active flag, then resets every entry.
// 0x0000000140C0BC80
void sub_0000000140C0BC80(Owner_140C0BC80* pThis)
{
    AcquireSRWLockExclusive(&pThis->pLock);
    pThis->nNext = 0;
    pThis->nd8 = 0;
    pThis->bActive = false;
    for (Entry_140C0BC80& e : pThis->entries)
    {
        e.nState = 0;
        e.Reset();
    }
    ReleaseSRWLockExclusive(&pThis->pLock);
}

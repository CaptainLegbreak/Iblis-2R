struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
struct Lock_1412D6B90
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // +0x08
    virtual void Unlock();                  // +0x10
};
struct Key_1412D6B90;
struct Map_1412D6B90 { char a[0x20]; };
struct Entry_1412D6B90
{
    unsigned int nLeft;                     // 0x00
    int nUntil;                             // 0x04
};
void* sub_0000000140BB2620(Map_1412D6B90* pMap, const Key_1412D6B90* pKey);   // 0x0000000140BB2620
Entry_1412D6B90* sub_00000001412D9340(Map_1412D6B90* pMap, const Key_1412D6B90* pKey);   // 0x00000001412D9340
struct Limiter_1412D6B90
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual bool IsClosed();                // +0x20
    char pad008[0x20 - 0x08];
    Lock_1412D6B90* pLock;                   // 0x020
    char pad028[0x36C - 0x28];
    int nState;                             // 0x36C
    char pad370[0x10];
    Map_1412D6B90 tEntries;                  // 0x380
};
void sub_00000001412D8FE0(Limiter_1412D6B90* pThis, const Key_1412D6B90* pKey);   // 0x00000001412D8FE0
struct Guard_1412D6B90
{
    Lock_1412D6B90* pLock;

    Guard_1412D6B90(Lock_1412D6B90* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412D6B90() { pLock->Unlock(); }
};
__forceinline int GetSeconds_1412D6B90()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    ULARGE_INTEGER tStamp;
    tStamp.HighPart = tTime.dwHighDateTime;
    tStamp.LowPart = tTime.dwLowDateTime;
    const long long nNanoseconds = static_cast<long long>(tStamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return (nNanoseconds / 1000000000ll);
}

inline bool Ask(Limiter_1412D6B90* pThis, const Key_1412D6B90* pKey)
{
    Lock_1412D6B90* pLock = pThis->pLock;
    pLock->Lock(0);
    if (pThis->IsClosed())
    {
        pLock->Unlock();
        return false;
    }
    if (sub_0000000140BB2620(&pThis->tEntries, pKey))
    {
        const int nNow = GetSeconds_1412D6B90();
        if (sub_00000001412D9340(&pThis->tEntries, pKey)->nUntil > nNow)
        {
            const bool bLeft = sub_00000001412D9340(&pThis->tEntries, pKey)->nLeft > 0;
            pLock->Unlock();
            return bLeft;
        }
    }
    sub_00000001412D8FE0(pThis, pKey);
    const bool bLeft = sub_00000001412D9340(&pThis->tEntries, pKey)->nLeft > 0;
    pLock->Unlock();
    return bLeft;
}
// Whether there is anything left for the key; asks again when its time is over.
// 0x00000001412D6B90
bool sub_00000001412D6B90(Limiter_1412D6B90* pThis, const Key_1412D6B90* pKey)
{
    if (pThis->nState != 1)
        return false;
    return Ask(pThis, pKey);
}

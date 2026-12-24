// Under the lock, passes the three texts (the last with an explicit length) to the handler as strings.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
inline unsigned long long Length_1412D35A0(const char* s)
{
    return *s ? strlen(s) : 0;
}

struct Text_1412D35A0 : String_1400357E0
{
    Text_1412D35A0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    Text_1412D35A0(const char* pText) { sub_000000014005CDB0(this, pText, Length_1412D35A0(pText)); }
    ~Text_1412D35A0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Lock_1412D35A0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_1412D35A0
{
    Lock_1412D35A0* pLock;

    Guard_1412D35A0(Lock_1412D35A0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412D35A0() { pLock->Unlock(); }
};

struct Handler_1412D35A0;
struct HandlerVtbl_1412D35A0
{
    void* pSlot0;
    void (*pfnHandle)(Handler_1412D35A0* pThis, const String_1400357E0& tA, const String_1400357E0& tB, const String_1400357E0& tC);
};
struct Handler_1412D35A0
{
    HandlerVtbl_1412D35A0* pVtbl;
};

struct Sink_1412D35A0
{
    void* pVtbl;                            // 0x00
    Handler_1412D35A0* pHandler;            // 0x08
    Lock_1412D35A0* pLock;                  // 0x10

    void Send(const char* szA, const char* szB, const char* szC, unsigned long long nC);
};

// 0x00000001412D35A0
void Sink_1412D35A0::Send(const char* szA, const char* szB, const char* szC, unsigned long long nC)
{
    Guard_1412D35A0 tGuard(pLock);
    if (szA && szB && szC && nC)
    {
        Handler_1412D35A0* pH = pHandler;
        auto pfn = pH->pVtbl->pfnHandle;
        pfn(pH, Text_1412D35A0(szA), Text_1412D35A0(szB), Text_1412D35A0(szC, nC));
    }
}

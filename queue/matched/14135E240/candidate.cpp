// Under the lock, passes the three texts (the last with an explicit length) to the handler as strings.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
inline unsigned long long Length_14135E240(const char* s)
{
    return *s ? strlen(s) : 0;
}

struct Text_14135E240 : String_140035890
{
    Text_14135E240(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    Text_14135E240(const char* pText) { sub_000000014005CDA0(this, pText, Length_14135E240(pText)); }
    ~Text_14135E240()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Lock_14135E240
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_14135E240
{
    Lock_14135E240* pLock;

    Guard_14135E240(Lock_14135E240* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14135E240() { pLock->Unlock(); }
};

struct Handler_14135E240;
struct HandlerVtbl_14135E240
{
    void* pSlot0;
    void (*pfnHandle)(Handler_14135E240* pThis, const String_140035890& tA, const String_140035890& tB, const String_140035890& tC);
};
struct Handler_14135E240
{
    HandlerVtbl_14135E240* pVtbl;
};

struct Sink_14135E240
{
    void* pVtbl;                            // 0x00
    Handler_14135E240* pHandler;            // 0x08
    Lock_14135E240* pLock;                  // 0x10

    void Send(const char* szA, const char* szB, const char* szC, unsigned long long nC);
};

// 0x000000014135E240
void Sink_14135E240::Send(const char* szA, const char* szB, const char* szC, unsigned long long nC)
{
    Guard_14135E240 tGuard(pLock);
    if (szA && szB && szC && nC)
    {
        Handler_14135E240* pH = pHandler;
        auto pfn = pH->pVtbl->pfnHandle;
        pfn(pH, Text_14135E240(szA), Text_14135E240(szB), Text_14135E240(szC, nC));
    }
}

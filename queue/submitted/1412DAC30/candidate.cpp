// Starts loading a file under "/game/": under the lock, reports error 14 (category 5) when a load is already running
// and error 7 when no path is given; otherwise marks the load running and hands the full path to the loader with a
// completion callable that holds this object and the request.
extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

extern void* g_0000000141711AB0[];   // 0x0000000141711AB0

struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ILock_1412D4F40
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_1412D4F40
{
    ILock_1412D4F40* pLock;
    Guard_1412D4F40(ILock_1412D4F40* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412D4F40() { pLock->Unlock(); }
};

struct ISink_1412DAC30
{
    virtual void Slot0();
    virtual void OnError(void* pRequest, unsigned long long nError, const char* szMessage);   // 0x08  nError: code in the low half, category in the high half
};

struct Capture14136C160
{
    void* p00;
    void* p08;
};

struct Callable14136C160
{
    void** pVtbl;
    Capture14136C160 tCapture;

    Callable14136C160(const Capture14136C160& t) : pVtbl(g_0000000141711AB0), tCapture(t) {}
};

struct Optional_1412DAC30
{
    char* pData;                            // 0x00  the String_1400357E0 when there is one
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aBuffer0;            // 0x18
    unsigned long long aBuffer1;            // 0x20
    bool bHasValue;                         // 0x28
};

// A callable kept in place: the callable's vtable is the first word of the buffer.
struct Function_1412DAC30
{
    union
    {
        Callable14136C160 tCallable;
        char aSpace[0x28];
    };

    Function_1412DAC30(const Capture14136C160& t) : tCallable(t) {}
};

struct Loader_1412DAC30
{
    void* pVtbl;                            // 0x00
    ILock_1412D4F40* pLock;                 // 0x08
    char pad10[0x10];
    ISink_1412DAC30 tSink;                  // 0x20
    char pad28[0x30];
    bool bLoading;                          // 0x58

    void sub_00000001412DAC30(void* pRequest, const char* szPath);
    void sub_00000001412DB0E0(String_1400357E0* pPath, Optional_1412DAC30* pOptions, bool bFlag, Function_1412DAC30* pDone);   // 0x00000001412DB0E0
};

// 0x00000001412DAC30
void Loader_1412DAC30::sub_00000001412DAC30(void* pRequest, const char* szPath)
{
    Guard_1412D4F40 tGuard(pLock);
    if (bLoading)
    {
        tSink.OnError(pRequest, 0x50000000Eull, "[INTERNAL] Pending request");
        return;
    }
    if (!szPath)
    {
        tSink.OnError(pRequest, 0x500000007ull, "[INTERNAL] Invalid agent uid");
        return;
    }
    Optional_1412DAC30 tOptions;
    String_1400357E0 sPath;
    sub_000000014005CDB0(&sPath, "/game/", 6);
    ((String_1400357E0*)&sPath)->append((const char*)((void*)szPath), szPath[0] != 0 ? strlen(szPath) : 0);
    bLoading = true;
    alignas(16) Capture14136C160 tCapture = { this, pRequest };
    Function_1412DAC30 tDone(tCapture);
    tOptions.bHasValue = false;
    sub_00000001412DB0E0(&sPath, &tOptions, true, &tDone);
    if (!(sPath.nCapacity & 0x8000000000000000ull))
    {
        void* pData = sPath.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

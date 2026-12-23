// Starts loading a file under "/game/": under the lock, reports error 14 (category 5) when a load is already running
// and error 7 when no path is given; otherwise marks the load running and hands the full path to the loader with a
// completion callable that holds this object and the request.
extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern void* g_00000001417FEEC0[];   // 0x00000001417FEEC0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_14135FCF0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_14135FCF0
{
    ILock_14135FCF0* pLock;
    Guard_14135FCF0(ILock_14135FCF0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14135FCF0() { pLock->Unlock(); }
};

struct ISink_141369600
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

    Callable14136C160(const Capture14136C160& t) : pVtbl(g_00000001417FEEC0), tCapture(t) {}
};

struct Optional_141369600
{
    char* pData;                            // 0x00  the String_140035890 when there is one
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aBuffer0;            // 0x18
    unsigned long long aBuffer1;            // 0x20
    bool bHasValue;                         // 0x28
};

// A callable kept in place: the callable's vtable is the first word of the buffer.
struct Function_141369600
{
    union
    {
        Callable14136C160 tCallable;
        char aSpace[0x28];
    };

    Function_141369600(const Capture14136C160& t) : tCallable(t) {}
};

struct Loader_141369600
{
    void* pVtbl;                            // 0x00
    ILock_14135FCF0* pLock;                 // 0x08
    char pad10[0x10];
    ISink_141369600 tSink;                  // 0x20
    char pad28[0x28];
    bool bLoading;                          // 0x50

    void sub_0000000141369600(void* pRequest, const char* szPath);
    void sub_0000000141369AB0(String_140035890* pPath, Optional_141369600* pOptions, bool bFlag, Function_141369600* pDone);   // 0x0000000141369AB0
};

// 0x0000000141369600
void Loader_141369600::sub_0000000141369600(void* pRequest, const char* szPath)
{
    Guard_14135FCF0 tGuard(pLock);
    if (bLoading)
    {
        tSink.OnError(pRequest, 0x50000000Eull, g_00000001415F6C40);
        return;
    }
    if (!szPath)
    {
        tSink.OnError(pRequest, 0x500000007ull, g_00000001415F6C40);
        return;
    }
    Optional_141369600 tOptions;
    String_140035890 sPath;
    sub_000000014005CDA0(&sPath, "/game/", 6);
    sub_000000014005F130((String_140035890*)&sPath, (const char*)((void*)szPath), szPath[0] != 0 ? strlen(szPath) : 0);
    bLoading = true;
    alignas(16) Capture14136C160 tCapture = { this, pRequest };
    Function_141369600 tDone(tCapture);
    tOptions.bHasValue = false;
    sub_0000000141369AB0(&sPath, &tOptions, true, &tDone);
    if (!(sPath.nCapacity & 0x8000000000000000ull))
    {
        void* pData = sPath.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

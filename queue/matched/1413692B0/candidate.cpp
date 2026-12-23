struct String_140035890;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
#include <string.h>
#include <emmintrin.h>

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

// The default allocator.
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The lock this loader guards its state with.
struct ILock_1413692B0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);     // slot 1
    virtual void Unlock();               // slot 2
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// Where the loader reports a failed request.
struct ErrorSink_1413692B0
{
    virtual void Slot0();
    virtual void Report(void* pRequest, unsigned long long nCode, const void* pCategory);   // slot 1
};

struct Loader_1413692B0;

// What the completion callback captures.
struct Capture_1413692B0
{
    Loader_1413692B0* pLoader;
    void* pRequest;
};

extern const char g_00000001417FED50[];   // 0x00000001417FED50
// The completion callback handed to the load, behind its own vtable.
struct Callback_1413692B0
{
    const void* pVtbl;
    Capture_1413692B0 tCapture;
    void* apRest[2];
    Callback_1413692B0(Capture_1413692B0 tFrom) : pVtbl(g_00000001417FED50) { _mm_storeu_ps((float*)&tCapture, *(__m128*)&tFrom); }
};

// Load options: nothing set.
struct Options_1413692B0
{
    void* apValue[5];
    bool bSet;
    Options_1413692B0() : bSet(false) {}
};

struct Path_1413692B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    Path_1413692B0() {}
    ~Path_1413692B0() { if (!(nCapacity & 0x8000000000000000ull)) { char* pOld = pData; sub_0000000140BB4BD0()->Free(pOld); } }
};
struct Guard_1413692B0
{
    ILock_1413692B0* pLock;
    Guard_1413692B0(ILock_1413692B0* pFrom) : pLock(pFrom) { pLock->Lock(false); }
    ~Guard_1413692B0() { pLock->Unlock(); }
};
struct Loader_1413692B0
{
    char _unk0x00[8];
    ILock_1413692B0* pLock;                 // 0x08
    char _unk0x10[0x20 - 0x10];
    ErrorSink_1413692B0 tErrors;            // 0x20
    char _unk0x28[0x50 - 0x28];
    bool bBusy;                             // 0x50

    void sub_0000000141369AB0(String_140035890* pPath, Options_1413692B0* pOptions, bool bFlag, Callback_1413692B0* pCallback);   // 0x0000000141369AB0
    void sub_00000001413692B0(void* pRequest, const char* pName);
};

// Starts loading /game/<name> for a request; reports busy (14) or a missing name (7) instead.
// 0x00000001413692B0
void Loader_1413692B0::sub_00000001413692B0(void* pRequest, const char* pName)
{
    Guard_1413692B0 tGuard(pLock);
    if (bBusy)
    {
        tErrors.Report(pRequest, 0x50000000Eull, g_00000001415F6C40);
    }
    else if (!pName)
    {
        tErrors.Report(pRequest, 0x500000007ull, g_00000001415F6C40);
    }
    else
    {
        Path_1413692B0 tPath;
        sub_000000014005CDA0((String_140035890*)&tPath, "/game/", 6);
        sub_000000014005F130((String_140035890*)&tPath, (const char*)((void*)pName), *pName ? strlen(pName) : 0);
        bBusy = true;
        sub_0000000141369AB0((String_140035890*)&tPath, &Options_1413692B0(), true, &Callback_1413692B0(Capture_1413692B0{ this, pRequest }));
    }
}

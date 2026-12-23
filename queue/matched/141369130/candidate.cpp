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
struct ILock_141369130
{
    virtual void Slot0();
    virtual void Lock(bool bShared);     // slot 1
    virtual void Unlock();               // slot 2
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// Where the loader reports a failed request.
struct ErrorSink_141369130
{
    virtual void Slot0();
    virtual void Report(void* pRequest, unsigned long long nCode, const void* pCategory);   // slot 1
};

struct Loader_141369130;

// What the completion callback captures.
struct Capture_141369130
{
    Loader_141369130* pLoader;
    void* pRequest;
};

extern const char g_00000001417FEDC8[];   // 0x00000001417FEDC8
// The completion callback handed to the load, behind its own vtable.
struct Callback_141369130
{
    const void* pVtbl;
    Capture_141369130 tCapture;
    void* apRest[2];
    Callback_141369130(Capture_141369130 tFrom) : pVtbl(g_00000001417FEDC8) { _mm_storeu_ps((float*)&tCapture, *(__m128*)&tFrom); }
};

// Load options: nothing set.
struct Options_141369130
{
    void* apValue[5];
    bool bSet;
    Options_141369130() : bSet(false) {}
};

struct Path_141369130
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    Path_141369130() {}
    ~Path_141369130() { if (!(nCapacity & 0x8000000000000000ull)) { char* pOld = pData; sub_0000000140BB4BD0()->Free(pOld); } }
};
struct Guard_141369130
{
    ILock_141369130* pLock;
    Guard_141369130(ILock_141369130* pFrom) : pLock(pFrom) { pLock->Lock(false); }
    ~Guard_141369130() { pLock->Unlock(); }
};
struct Loader_141369130
{
    char _unk0x00[8];
    ILock_141369130* pLock;                 // 0x08
    char _unk0x10[0x20 - 0x10];
    ErrorSink_141369130 tErrors;            // 0x20
    char _unk0x28[0x50 - 0x28];
    bool bBusy;                             // 0x50

    void sub_0000000141369AB0(String_140035890* pPath, Options_141369130* pOptions, bool bFlag, Callback_141369130* pCallback);   // 0x0000000141369AB0
    void sub_0000000141369130(void* pRequest, const char* pName);
};

// Starts loading /game/<name> for a request; reports busy (14) or a missing name (7) instead.
// 0x0000000141369130
void Loader_141369130::sub_0000000141369130(void* pRequest, const char* pName)
{
    Guard_141369130 tGuard(pLock);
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
        Path_141369130 tPath;
        sub_000000014005CDA0((String_140035890*)&tPath, "/game/", 6);
        sub_000000014005F130((String_140035890*)&tPath, (const char*)((void*)pName), *pName ? strlen(pName) : 0);
        bBusy = true;
        sub_0000000141369AB0((String_140035890*)&tPath, &Options_141369130(), true, &Callback_141369130(Capture_141369130{ this, pRequest }));
    }
}

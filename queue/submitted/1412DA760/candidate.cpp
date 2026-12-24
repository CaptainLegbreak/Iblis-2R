struct String_1400357E0;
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

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// The default allocator.
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The lock this loader guards its state with.
struct ILock_1412DA760
{
    virtual void Slot0();
    virtual void Lock(bool bShared);     // slot 1
    virtual void Unlock();               // slot 2
};

// Where the loader reports a failed request.
struct ErrorSink_1412DA760
{
    virtual void Slot0();
    virtual void Report(void* pRequest, unsigned long long nCode, const void* pCategory);   // slot 1
};

struct Loader_1412DA760;

// What the completion callback captures.
struct Capture_1412DA760
{
    Loader_1412DA760* pLoader;
    void* pRequest;
};

extern const char g_00000001417119D0[];   // 0x00000001417119D0
// The completion callback handed to the load, behind its own vtable.
struct Callback_1412DA760
{
    const void* pVtbl;
    Capture_1412DA760 tCapture;
    void* apRest[2];
    Callback_1412DA760(Capture_1412DA760 tFrom) : pVtbl(g_00000001417119D0) { _mm_storeu_ps((float*)&tCapture, *(__m128*)&tFrom); }
};

// Load options: nothing set.
struct Options_1412DA760
{
    void* apValue[5];
    bool bSet;
    Options_1412DA760() : bSet(false) {}
};

struct Path_1412DA760
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    Path_1412DA760() {}
    ~Path_1412DA760() { if (!(nCapacity & 0x8000000000000000ull)) { char* pOld = pData; sub_0000000140B3AC60()->Free(pOld); } }
};
struct Guard_1412DA760
{
    ILock_1412DA760* pLock;
    Guard_1412DA760(ILock_1412DA760* pFrom) : pLock(pFrom) { pLock->Lock(false); }
    ~Guard_1412DA760() { pLock->Unlock(); }
};
struct Loader_1412DA760
{
    char _unk0x00[8];
    ILock_1412DA760* pLock;                 // 0x08
    char _unk0x10[0x20 - 0x10];
    ErrorSink_1412DA760 tErrors;            // 0x20
    char _unk0x28[0x58 - 0x28];
    bool bBusy;                             // 0x58

    void sub_00000001412DB0E0(String_1400357E0* pPath, Options_1412DA760* pOptions, bool bFlag, Callback_1412DA760* pCallback);   // 0x00000001412DB0E0
    void sub_00000001412DA760(void* pRequest, const char* pName);
};

// Starts loading /game/<name> for a request; reports busy (14) or a missing name (7) instead.
// 0x00000001412DA760
void Loader_1412DA760::sub_00000001412DA760(void* pRequest, const char* pName)
{
    Guard_1412DA760 tGuard(pLock);
    if (bBusy)
    {
        tErrors.Report(pRequest, 0x50000000Eull, "[INTERNAL] Pending request");
    }
    else if (!pName)
    {
        tErrors.Report(pRequest, 0x500000007ull, "[INTERNAL] Invalid agent uid");
    }
    else
    {
        Path_1412DA760 tPath;
        sub_000000014005CDB0((String_1400357E0*)&tPath, "/game/", 6);
        ((String_1400357E0*)&tPath)->append((const char*)((void*)pName), *pName ? strlen(pName) : 0);
        bBusy = true;
        sub_00000001412DB0E0((String_1400357E0*)&tPath, &Options_1412DA760(), true, &Callback_1412DA760(Capture_1412DA760{ this, pRequest }));
    }
}

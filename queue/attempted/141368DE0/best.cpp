#include "D2R/BlzString.h"
#include "D2R/Allocator.h"
#include <string.h>

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

// The lock this loader guards its state with.
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_141368DE0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);     // slot 1
    virtual void Unlock();               // slot 2
};

// An error code and its kind, passed by value in one register.
struct ErrorCode_141368DE0
{
    int nCode;
    int nKind;
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// Where the loader reports a failed request.
struct ErrorSink_141368DE0
{
    virtual void Slot0();
    virtual void Report(void* pRequest, unsigned long long nCode, const void* pCategory);   // slot 1
};

struct Loader_141368DE0;

// What the completion callback captures.
struct Capture_141368DE0
{
    Loader_141368DE0* pLoader;
    void* pRequest;
};

// The completion callback handed to the load, behind its own vtable.
extern const char g_00000001417FED20[];
struct Callback_141368DE0
{
    const void* pVtbl;
    Capture_141368DE0 tCapture;
    Callback_141368DE0(Capture_141368DE0 tFrom) : pVtbl(g_00000001417FED20), tCapture(tFrom) {}
};
extern const char g_00000001417FED20[];   // 0x00000001417FED20

// Load options: nothing set.
struct Options_141368DE0
{
    char aValue[0x28];
    bool bSet;
    Options_141368DE0() : bSet(false) {}
};

struct Loader_141368DE0
{
    char _unk0x00[8];
    ILock_141368DE0* pLock;                 // 0x08
    char _unk0x10[0x20 - 0x10];
    ErrorSink_141368DE0 tErrors;            // 0x20
    char _unk0x28[0x50 - 0x28];
    bool bBusy;                             // 0x50

    void sub_0000000141369AB0(String_140035890* pPath, Options_141368DE0* pOptions, bool bFlag, Callback_141368DE0* pCallback);   // 0x0000000141369AB0
    void sub_0000000141368DE0(void* pRequest, const char* pName);
};

// Starts loading /game/<name> for a request; reports busy (14) or a missing name (7) instead.
// 0x0000000141368DE0
void Loader_141368DE0::sub_0000000141368DE0(void* pRequest, const char* pName)
{
    ILock_141368DE0* pLock = this->pLock;
    pLock->Lock(false);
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
        Options_141368DE0 tOptions;
        union PathStorage { String_140035890 tPath; PathStorage() {} ~PathStorage() {} } u;
        String_140035890& tPath = u.tPath;
        sub_000000014005CDA0(&tPath, "/game/", 6);
        sub_000000014005F130(&tPath, pName, *pName ? strlen(pName) : 0);
        Callback_141368DE0 tCallback(Capture_141368DE0{ this, pRequest });
        bBusy = true;
        sub_0000000141369AB0(&tPath, &tOptions, true, &tCallback);
        if (!((tPath.nCapacity >> 63) & 1))
            sub_0000000140BB4BD0()->Free(tPath.pData);
    }
    pLock->Unlock();
}

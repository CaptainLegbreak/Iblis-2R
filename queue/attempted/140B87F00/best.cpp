#include <string.h>

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Lock_140BC8ED0
{
    void* pLock;                            // 0x00
    unsigned long long nReaders;            // 0x08
    void* hSemaphore;                       // 0x10

    void UnlockReader()
    {
        AcquireSRWLockExclusive(this);
        if (--nReaders == 0)
            ReleaseSemaphore(hSemaphore, 1, nullptr);
        ReleaseSRWLockExclusive(this);
    }
    void UnlockWriter() { ReleaseSemaphore(hSemaphore, 1, nullptr); }
};
struct Guard_140BC8ED0
{
    Lock_140BC8ED0* pReader;                // 0x00
    bool bOwnsReader;                       // 0x08
    Lock_140BC8ED0* pWriter;                // 0x10
    bool bOwnsWriter;                       // 0x18
    unsigned int nKind;                     // 0x20
    unsigned int nMode;                     // 0x24
    bool bDirty;                            // 0x28

    __forceinline Guard_140BC8ED0(unsigned int nLockKind)
        : pReader(nullptr), bOwnsReader(false), pWriter(nullptr), bOwnsWriter(false), nKind(nLockKind), nMode(2), bDirty(false)
    {
    }
    __forceinline ~Guard_140BC8ED0()
    {
        if (bOwnsWriter)
            pWriter->UnlockWriter();
        if (bOwnsReader)
            pReader->UnlockReader();
    }
};

struct UnknownFields_140B87F00
{
    void* pFields;                          // 0x00

    UnknownFields_140B87F00() : pFields(nullptr) {}
    ~UnknownFields_140B87F00();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf message: three numbers.
struct Message_140B87F00
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140B87F00 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140B87F00() : pVtbl(g_00000001416DE220) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140B87F00() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Request_140BCA8B0;
struct Text_140BCA8B0;
struct Store_140BCA8B0
{
    bool sub_0000000140BCA8B0(const Request_140BCA8B0* pRequest, Text_140BCA8B0* pName, Guard_140BC8ED0* pGuard);   // 0x0000000140BCA8B0
};

struct Service_140B87F00
{
    char unk0x000000[0xA8];
    unsigned int nRegion;                   // 0x0000A8
    char unk0x0000AC[0xF0 - 0xAC];
    Store_140BCA8B0 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    volatile int nState;                    // 0x50819C
};
struct Manager
{
    char unk0x000000[0x50B4A8];
    Service_140B87F00* pService;            // 0x50B4A8

    __forceinline bool IsReady() const { return pService && pService->nState == 1; }
};
Manager* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// Asks the running service for the name of an account by its number. Says whether there was one.
// 0x0000000140B87F00
bool sub_0000000140B87F00(unsigned int nId, Text_140BCA8B0* pName)
{
    Manager* pManager = sub_0000000140B8B7B0();
    if (!pManager->IsReady())
        return false;
    Message_140B87F00 tRequest;
    tRequest.set_id(nId);
    tRequest.set_kind(pManager->pService->nRegion);
    tRequest.set_limit(100);
    Guard_140BC8ED0 tGuard(0);
    return pManager->pService->tStore.sub_0000000140BCA8B0((const Request_140BCA8B0*)&tRequest, pName, &tGuard);
}

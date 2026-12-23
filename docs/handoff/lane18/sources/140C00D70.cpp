#include <atomic>
#include <string.h>
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct UnknownFields_140C00D70
{
    void* pFields;                          // 0x00

    UnknownFields_140C00D70() : pFields(nullptr) {}
    ~UnknownFields_140C00D70();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message: three numbers.
struct Message_140C00D70
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C00D70 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18
    unsigned int nKind;                     // 0x1C
    unsigned int nLimit;                    // 0x20

    __forceinline Message_140C00D70() : pVtbl(g_00000001417CBF80), nCachedSize(0), nId(0), nKind(0), nLimit(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Message_140C00D70() { pVtbl = g_00000001417CBF80; }
};

// A string with a buffer of its own; the capacity's top bit marks that the buffer is in use.
struct Name_140C00D70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x38];                     // 0x18

    Name_140C00D70() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { aBuffer[0] = 0; }
};
// What is known of an account; the flags tell which parts were found.
struct Info_140C00D70
{
    unsigned long long nId;                 // 0x000
    Name_140C00D70 tName;                   // 0x008
    bool bHas58;                            // 0x058
    char unk0x059[0x68 - 0x59];
    bool bHas68;                            // 0x068
    char unk0x069[0x190 - 0x69];
    bool bHas190;                           // 0x190
    char unk0x191[0x19C - 0x191];
    bool bHas19C;                           // 0x19C

    Info_140C00D70() : nId(0), bHas58(false), bHas68(false), bHas190(false), bHas19C(false) {}
};
struct Identity_140C00D70;
struct Store_140C00D70
{
    void sub_0000000140C48110(const Identity_140C00D70* pIdentity, Info_140C00D70* pInfo);   // 0x0000000140C48110
};

// The message that holds the identity; a message without one hands out the default instance's.
struct Holder_140C00D70
{
    char unk0x00[0x18];
    Identity_140C00D70* pIdentity;          // 0x18

    const Identity_140C00D70* Get() const { return pIdentity ? pIdentity : default_instance_->pIdentity; }
    static Holder_140C00D70* default_instance_;   // 0x0000000141E0F938
};
struct Session_140C00D70
{
    char unk0x000000[0xF0];
    Store_140C00D70 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct Manager_140C00D70
{
    char unk0x000000[0x50B4A8];
    Session_140C00D70* pSession;            // 0x50B4A8
    Holder_140C00D70 tHolder;               // 0x50B4B0

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Asks the running session for the account of its own player.
// 0x0000000140C00D70
Info_140C00D70 sub_0000000140C00D70()
{
    Manager_140C00D70* pManager = (Manager_140C00D70*)sub_0000000140C062C0();
    Info_140C00D70 tInfo;
    if (pManager->IsReady())
    {
        Store_140C00D70* pStore = &pManager->pSession->tStore;
        Message_140C00D70 tRequest;
        pStore->sub_0000000140C48110(pManager->tHolder.Get(), &tInfo);
    }
    return tInfo;
}

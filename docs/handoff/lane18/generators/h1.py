from atom import *
v='140C00D70'
s='#include <atomic>\n#include <string.h>\n'+f'''struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct UnknownFields_{v}
{{
    void* pFields;                          // 0x00

    UnknownFields_{v}() : pFields(nullptr) {{}}
    ~UnknownFields_{v}();   // 0x0000000140A7CCF0
}};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message: three numbers.
struct Message_{v}
{{
    const void* pVtbl;                      // 0x00
    UnknownFields_{v} tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18

    __forceinline Message_{v}() : pVtbl(g_00000001417CBF80), nCachedSize(0)
    {{
        memset(&nHasBits, 0, sizeof(nHasBits));
        memset(aFields, 0, sizeof(aFields));
    }}
    __forceinline ~Message_{v}() {{ pVtbl = g_00000001417CBF80; }}
}};

// A string with a buffer of its own; the capacity's top bit marks that the buffer is in use.
struct Name_{v}
{{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x38];                     // 0x18

    Name_{v}() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) {{ aBuffer[0] = 0; }}
}};
// What is known of an account; the flags tell which parts were found.
struct Info_{v}
{{
    unsigned long long nId;                 // 0x000
    Name_{v} tName;                   // 0x008
    bool bHas58;                            // 0x058
    char unk0x059[0x68 - 0x59];
    bool bHas68;                            // 0x068
    char unk0x069[0x190 - 0x69];
    bool bHas190;                           // 0x190
    char unk0x191[0x19C - 0x191];
    bool bHas19C;                           // 0x19C

    Info_{v}() : nId(0), bHas58(false), bHas68(false), bHas190(false), bHas19C(false) {{}}
}};
struct Identity_{v};
struct Store_{v}
{{
    void sub_0000000140C48110(const Identity_{v}* pIdentity, Info_{v}* pInfo);   // 0x0000000140C48110
}};

// The message that holds the identity; a message without one hands out the default instance's.
struct Holder_{v}
{{
    char unk0x00[0x18];
    Identity_{v}* pIdentity;          // 0x18

    const Identity_{v}* Get() const {{ return pIdentity ? pIdentity : default_instance_->pIdentity; }}
    static Holder_{v}* default_instance_;   // 0x0000000141E0F938
}};
struct Session_{v}
{{
    char unk0x000000[0xF0];
    Store_{v} tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
}};
struct Manager_{v}
{{
    char unk0x000000[0x50B4A8];
    Session_{v}* pSession;            // 0x50B4A8
    Holder_{v} tHolder;               // 0x50B4B0

    bool IsReady() const {{ return pSession && pSession->nState.load() == 1; }}
}};

// Asks the running session for the account of its own player.
// 0x0000000140C00D70
Info_{v} sub_0000000140C00D70()
{{
    Manager_{v}* pManager = (Manager_{v}*)sub_0000000140C062C0();
    Info_{v} tInfo;
    if (pManager->IsReady())
    {{
        Message_{v} tRequest;
        pManager->pSession->tStore.sub_0000000140C48110(pManager->tHolder.Get(), &tInfo);
    }}
    return tInfo;
}}
'''
w(v,'a0',s)
w(v,'a1',s.replace("memset(&nHasBits, 0, sizeof(nHasBits));\n        memset(aFields, 0, sizeof(aFields));","memset(&nHasBits, 0, sizeof(nHasBits));\n        aFields[0] = 0;\n        aFields[1] = 0;\n        aFields[2] = 0;"))
w(v,'a2',s.replace("pVtbl(g_00000001417CBF80), nCachedSize(0)\n    {\n        memset(&nHasBits, 0, sizeof(nHasBits));\n        memset(aFields, 0, sizeof(aFields));","pVtbl(g_00000001417CBF80)\n    {\n        memset(&nHasBits, 0, sizeof(nHasBits));\n        memset(&nCachedSize, 0, sizeof(nCachedSize) + sizeof(aFields));"))

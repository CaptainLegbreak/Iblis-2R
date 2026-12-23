from atom import *
v='140C0D4A0'
s=f'''#include <atomic>
struct IAllocator_415AEB00
{{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
}};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_{v}
{{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_{v}() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) {{ aBuffer[0] = 0; }}
    ~String_{v}()
    {{
        if (!bLocal)
        {{
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }}
    }}
}};
struct Object_14008B440;
void sub_000000014008B440(Object_14008B440* pObject);   // 0x000000014008B440
struct Presence_{v}
{{
    char unk0x000[0x120];

    ~Presence_{v}() {{ sub_000000014008B440((Object_14008B440*)this); }}
}};

// A value that may be missing.
template <typename T>
struct Optional_{v}
{{
    alignas(T) char aValue[sizeof(T)];
    bool bSet;

    Optional_{v}() : bSet(false) {{}}
    ~Optional_{v}()
    {{
        if (bSet)
            ((T*)aValue)->~T();
        bSet = false;
    }}
}};
// What is known of an account.
struct Info_{v}
{{
    unsigned int nRegion;                   // 0x000
    unsigned int nId;                       // 0x004
    String_{v} tName;                 // 0x008
    Optional_{v}<String_{v}> tFullName;       // 0x030
    Optional_{v}<unsigned long long> tTime;         // 0x060
    Optional_{v}<Presence_{v}> tPresence;     // 0x070
    Optional_{v}<unsigned int> tFlags;              // 0x198

    Info_{v}() : nRegion(0), nId(0) {{}}
}};
struct Identity_{v};
struct Store_{v}
{{
    bool sub_0000000140C48110(const Identity_{v}* pIdentity, Info_{v}* pInfo);   // 0x0000000140C48110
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
struct AccountStorage_{v}
{{
    char unk0x0000[0x2AF8];
    Session_{v}* pSession;            // 0x2AF8
    Holder_{v} tHolder;               // 0x2B00

    bool IsReady() const {{ return pSession && pSession->nState.load() == 1; }}
}};

// The number of the account that is signed in, or 0.
// 0x0000000140C0D4A0
unsigned int sub_0000000140C0D4A0(AccountStorage_{v}* pThis)
{{
    if (!pThis->IsReady())
        return 0;
    Info_{v} tInfo;
    if (!pThis->pSession->tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo))
        return 0;
    return tInfo.nId;
}}
'''
w(v,'a0',s)
w(v,'a1',s.replace("    if (!pThis->pSession->tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo))\n        return 0;\n    return tInfo.nId;","    return pThis->pSession->tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo) ? tInfo.nId : 0;"))
w(v,'a2',s.replace("    if (!pThis->pSession->tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo))\n        return 0;\n    return tInfo.nId;","    Store_140C0D4A0* pStore = &pThis->pSession->tStore;\n    return pStore->sub_0000000140C48110(pThis->tHolder.Get(), &tInfo) ? tInfo.nId : 0;"))
w(v,'a3',s.replace("    if (!pThis->IsReady())\n        return 0;\n","    unsigned int nId = 0;\n    if (!pThis->IsReady())\n        return nId;\n").replace("    if (!pThis->pSession->tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo))\n        return 0;\n    return tInfo.nId;","    if (pThis->pSession->tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo))\n        nId = tInfo.nId;\n    return nId;"))

import os
W='/home/claude/iblis-2r/work/'
IMPORTS='''struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
'''
GUARD='''struct Lock_140C44300
{
    void* pLock;                            // 0x00
    unsigned long long nReaders;            // 0x08
    void* hSemaphore;                       // 0x10

    void UnlockReader()
    {
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)this);
        if (--nReaders == 0)
            ReleaseSemaphore(hSemaphore, 1, nullptr);
        ReleaseSRWLockExclusive((_RTL_SRWLOCK*)this);
    }
    void UnlockWriter() { ReleaseSemaphore(hSemaphore, 1, nullptr); }
};
struct ReadHold_140C44300
{
    Lock_140C44300* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    ReadHold_140C44300() : pLock(nullptr), bOwns(false) {}
    ~ReadHold_140C44300()
    {
        if (bOwns)
            pLock->UnlockReader();
    }
};
struct WriteHold_140C44300
{
    Lock_140C44300* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    WriteHold_140C44300() : pLock(nullptr), bOwns(false) {}
    ~WriteHold_140C44300()
    {
        if (bOwns)
            pLock->UnlockWriter();
    }
};
// Holds the lock of a store for one lookup.
struct Guard_140C44300
{
    ReadHold_140C44300 tReader;             // 0x00
    WriteHold_140C44300 tWriter;            // 0x10
    unsigned int nKind;                     // 0x20
    unsigned int nMode;                     // 0x24
    bool bDirty;                            // 0x28

    Guard_140C44300(unsigned int nLockKind) : nKind(nLockKind), nMode(2), bDirty(false) {}
};
'''
def message(v,vt,fields):
    s=f'''struct UnknownFields_{v}
{{
    void* pFields;                          // 0x00

    UnknownFields_{v}() : pFields(nullptr) {{}}
    ~UnknownFields_{v}();   // 0x0000000140A7CCF0
}};
extern void* {vt}[];   // 0x{vt[2:]}

// A generated protobuf message.
struct Message_{v}
{{
    const void* pVtbl;                      // 0x00
    UnknownFields_{v} tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
'''
    o=0x18
    for t,n in fields:
        s+=f"    {t} {n};".ljust(44)+f"// 0x{o:02X}\n"; o+=4
    s+=f'''
    __forceinline Message_{v}() : pVtbl({vt}), nHasBits(0), nCachedSize(0) {{}}
    __forceinline ~Message_{v}() {{ pVtbl = {vt}; }}
'''
    for i,(t,n) in enumerate(fields): s+=f"    void set_{n}({t} n) {{ nHasBits |= {1<<i}; {n} = n; }}\n"
    return s+"};\n"
def service(v,store,region=True):
    r="    unsigned int nRegion;                   // 0x0000A8\n    char unk0x0000AC[0xF0 - 0xAC];\n" if region else "    char unk0x0000A8[0xF0 - 0xA8];\n"
    return f'''struct Service_{v}
{{
    char unk0x000000[0xA8];
{r}    {store}                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
}};
struct Manager_{v}
{{
    char unk0x000000[0x50B4A8];
    Service_{v}* pService;            // 0x50B4A8

    bool IsReady() const {{ return pService && pService->nState.load() == 1; }}
}};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
'''
def w(v,k,s): os.makedirs(W+v,exist_ok=True); open(f'{W}{v}/{k}.cpp','w').write(s)

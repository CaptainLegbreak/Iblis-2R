from atom import *
v='140C0DE20'
UN='''
    // Lets go of the lock that was taken for the lookup.
    void Unlock()
    {
        if (nMode == 0)
        {
            if (bDirty)
            {
                tReader.pLock->UnlockReader();
                tReader.bOwns = false;
            }
        }
        else if (nMode == 1)
        {
            if (bDirty)
            {
                tWriter.pLock->UnlockWriter();
                tWriter.bOwns = false;
            }
        }
    }
};
'''
GU=GUARD.rstrip(); assert GU.endswith("};"); GU=GU[:-2].rstrip()+"\n"+UN
def msgs(v): return f'''struct UnknownFields_{v}
{{
    void* pFields;                          // 0x00

    UnknownFields_{v}() : pFields(nullptr) {{}}
    ~UnknownFields_{v}();   // 0x0000000140A7CCF0
}};
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// The base of the generated protobuf messages.
struct MessageBase_{v}
{{
    const void* pVtbl;                      // 0x00

    __forceinline MessageBase_{v}() : pVtbl(g_000000014176C5F0) {{}}
    __forceinline ~MessageBase_{v}() {{ pVtbl = g_000000014176C5F0; }}
}};
// A message with one number.
struct Request_{v} : MessageBase_{v}
{{
    UnknownFields_{v} tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    __forceinline Request_{v}() : nCachedSize(0) {{ pVtbl = g_00000001417CBD98; memset(&nHasBits, 0, sizeof(nHasBits)); }}
    __forceinline ~Request_{v}() {{ pVtbl = g_00000001417CBD98; }}
    void set_nId(unsigned int n) {{ nHasBits |= 1; nId = n; }}
}};
// A message with three numbers.
struct Response_{v} : MessageBase_{v}
{{
    UnknownFields_{v} tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18
    unsigned int nKind;                     // 0x1C
    unsigned int nLimit;                    // 0x20

    __forceinline Response_{v}() : nCachedSize(0), nId(0), nKind(0), nLimit(0) {{ pVtbl = g_00000001417CBF80; memset(&nHasBits, 0, sizeof(nHasBits)); }}
    __forceinline ~Response_{v}() {{ pVtbl = g_00000001417CBF80; }}
}};
'''
def stor(v,store): return f'''struct Session_{v}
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

    bool IsReady() const {{ return pSession && pSession->nState.load() == 1; }}
}};
'''
if __name__=='__main__':
    H='#include <atomic>\n#include <string.h>\n'+IMPORTS+GU+msgs(v)+f'''struct Store_{v}
{{
    bool sub_0000000140C466A0(const Request_{v}* pRequest, Response_{v}* pResponse, Guard_140C44300* pGuard);   // 0x0000000140C466A0
}};
'''+stor(v,0)+f'''
// Finds the number that belongs to an account's number. Says whether there was one.
// 0x0000000140C0DE20
'''
    sig=f"bool sub_0000000140C0DE20(AccountStorage_{v}* pThis, unsigned int nId, unsigned long long* pResult)\n{{\n"
    call=f"tStore.sub_0000000140C466A0(&tRequest, &tResponse, &tGuard)"
    I2="        "
    def body(order,ref,early):
        S={'Q':f"Request_{v} tRequest;",'A':"tRequest.set_nId(nId);",'P':f"Response_{v} tResponse;",'G':"Guard_140C44300 tGuard(0);",'S':f"Store_{v}& tStore = pThis->pSession->tStore;"}
        c=call if 'S' in order else "pThis->pSession->"+call
        return sig+"    bool bFound = false;\n    if (pThis->IsReady())\n    {\n"+''.join(I2+S[x]+"\n" for x in order)+f"{I2}if ({c})\n{I2}{{\n{I2}    tGuard.Unlock();\n{I2}    *pResult = tResponse.nId;\n{I2}    bFound = true;\n{I2}}}\n    }}\n    return bFound;\n}}\n"
    for o in('QAPG','SQAPG','QASPG','QAPGS','PQAG','SPQAG','QPAG'):
        w(v,'a'+o,H+body(o,0,0))

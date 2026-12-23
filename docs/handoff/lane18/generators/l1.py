from atom import *
from j1 import GU
from k1 import NOAL
v='140C0E780'
def build(keyarr,mctor,sets,na,order,optfl=''):
    F="    unsigned int aFields[3];                // 0x18  the id, the kind and the limit\n" if keyarr else "    unsigned int nId;                       // 0x18\n    unsigned int nKind;                     // 0x1C\n    unsigned int nLimit;                    // 0x20\n"
    f=lambda i,n:f"aFields[{i}]" if keyarr else n
    N=NOAL[4:].split("\n    ")
    nn=(N[0]+"\n"+N[1]) if na else ""
    key=f'''struct UnknownFields_{v}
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
// An account's id: its number, the region it lives in and a limit.
struct Key_{v} : MessageBase_{v}
{{
    UnknownFields_{v} tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
{F}
    __forceinline Key_{v}() {mctor}
    __forceinline ~Key_{v}() {{ pVtbl = g_00000001417CBF80; }}
    void set_nId(unsigned int n) {{ nHasBits |= 1; {f(0,"nId")} = n; }}
    void set_nKind(unsigned int n) {{ nHasBits |= 2; {f(1,"nKind")} = n; }}
    void set_nLimit(unsigned int n) {{ nHasBits |= 4; {f(2,"nLimit")} = n; }}
}};
// A message with one number.
struct Account_{v} : MessageBase_{v}
{{
    UnknownFields_{v} tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    __forceinline Account_{v}() : nCachedSize(0) {{ pVtbl = g_00000001417CBD98; memset(&nHasBits, 0, sizeof(nHasBits)); }}
    __forceinline ~Account_{v}() {{ pVtbl = g_00000001417CBD98; }}
    void set_nId(unsigned int n) {{ nHasBits |= 1; nId = n; }}
}};
'''
    opt=f'''// A value that may be missing.
template <typename T>
struct Optional_{v}
{{
    T tValue;                               // 0x00
    bool bHasValue;                         // sizeof(T)

    Optional_{v}(const Optional_{v}& tOther) : bHasValue(tOther.bHasValue)
    {{
        if (bHasValue)
            new (&tValue) T(tOther.tValue);
    }}
    Optional_{v}& Move(Optional_{v}&& tOther)
    {{
        if (tOther.bHasValue && bHasValue)
            tValue = tOther.tValue;
        else if (tOther.bHasValue)
        {{
            new (&tValue) T(tOther.tValue);
            bHasValue = true;
        }}
        else if (bHasValue)
            bHasValue = false;
        return *this;
    }}
    Optional_{v}& operator=(const Optional_{v}& tOther) {{ return Move(Optional_{v}(tOther)); }}
}};
struct Record_140C0B2C0
{{
    char unk0x00[0x70];
    Optional_{v}<unsigned long long> tValue70;   // 0x70

    ~Record_140C0B2C0();   // 0x0000000140C0B2C0
}};
struct Optional_140C516A0
{{
    alignas(16) char tValue[0xDA8];         // 0x000
    bool bHasValue;                         // 0xDA8

    Optional_140C516A0() : bHasValue(false) {{}}
    ~Optional_140C516A0()
    {{
        if (bHasValue)
            ((Record_140C0B2C0*)tValue)->~Record_140C0B2C0();
        bHasValue = false;
    }}
}};
'''
    store=f'''struct Lock_140C44300;
bool sub_0000000140C44300(Guard_140C44300* pGuard, Lock_140C44300* pLock);   // 0x0000000140C44300
struct Owner_140C46460;
struct Key_140C46460;
bool sub_0000000140C4AEA0(Owner_140C46460* pOwner, Key_140C46460* pKey, long long* pIndex, void* pUnused, void* pContext);   // 0x0000000140C4AEA0
struct Entry_{v}
{{
    char unk0x00[0x48];
    unsigned int nAccount;                  // 0x48
    char unk0x4C[0x04];
    bool bHasAccount;                       // 0x50
    char unk0x51[0x3F];
    bool bValid;                            // 0x90
    char unk0x91[0x07];
}};
struct Store_{v}
{{
    char unk0x00000[0x1E188];
    Entry_{v}* pEntries;              // 0x1E188

    {nn}Optional_140C516A0 sub_0000000140C462C0(const Key_{v}* pKey, Guard_140C44300* pGuard);   // 0x0000000140C462C0

    // Finds the entry of a number, under the caller's lock.
    __forceinline bool Find(unsigned int nId, long long* pIndex, Guard_140C44300* pGuard)
    {{
        Key_{v} tKey;
        {sets}
        return sub_0000000140C4AEA0((Owner_140C46460*)this, (Key_140C46460*)&tKey, pIndex, nullptr, pGuard);
    }}
    // Gets the account that a number belongs to (0x0000000140C46460 is its own copy).
    __forceinline bool GetAccount(unsigned int nId, Account_{v}* pAccount, Guard_140C44300* pGuard)
    {{
        sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
        long long nIndex;
        if (Find(nId, &nIndex, pGuard))
        {{
            const Entry_{v}* pEntry = &pEntries[nIndex];
            if (pEntry->bValid && pEntry->bHasAccount)
            {{
                pAccount->set_nId(pEntry->nAccount);
                return true;
            }}
        }}
        return false;
    }}
}};
struct Session_{v}
{{
    char unk0x000000[0xA8];
    unsigned int nRegion;                   // 0x0000A8
    char unk0x0000AC[0xF0 - 0xAC];
    Store_{v} tStore;                 // 0x0000F0
    char unk0x01E280[0x50819C - 0xF0 - sizeof(Store_{v})];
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
    S={'K':f"Key_{v} tKey;",'A':"tKey.set_nId(nId);",'B':"tKey.set_nKind(pThis->pSession->nRegion);",'L':"tKey.set_nLimit(100);",'C':f"Account_{v} tAccount;",'G':"Guard_140C44300 tGuard(0);"}
    body=''.join("        "+S[x]+"\n" for x in order)
    return '#include <atomic>\n#include <new>\n#include <string.h>\n'+IMPORTS+GU.replace("struct Lock_140C44300\n{","struct Lock_140C44300\n{")+key+opt+store.replace("struct Lock_140C44300;\n","")+f'''
// Finds the account that a number belongs to, and the presence of the number's own record when it has one.
// 0x0000000140C0E780
bool sub_0000000140C0E780(AccountStorage_{v}* pThis, unsigned int nId, unsigned long long* pAccount, Optional_{v}<unsigned long long>* pPresence)
{{
    bool bFound = false;
    if (pThis->IsReady())
    {{
{body}        if (pThis->pSession->tStore.GetAccount(nId, &tAccount, &tGuard))
        {{
            tGuard.Unlock();
            *pAccount = tAccount.nId;
            bFound = true;
            Guard_140C44300 tRecordGuard(0);
            Optional_140C516A0 tRecord = pThis->pSession->tStore.sub_0000000140C462C0(&tKey, &tRecordGuard);
            if (tRecord.bHasValue)
            {{
                tRecordGuard.Unlock();
                *pPresence = ((const Record_140C0B2C0*)tRecord.tValue)->tValue70;
            }}
        }}
    }}
    return bFound;
}}
'''
if __name__=='__main__':
    Zs=[": nCachedSize(0) { pVtbl = g_00000001417CBF80; memset(&nHasBits, 0, sizeof(nHasBits)); }"]
    SE=["tKey.set_nId(nId);\n        tKey.set_nLimit(100);\n        tKey.set_nKind(0x4F5349);","tKey.set_nId(nId);\n        tKey.set_nKind(0x4F5349);\n        tKey.set_nLimit(100);"]
    for ka in(0,1):
        for se in(0,1):
            for na in(0,1):
                for o in('KABLCG','KBALCG','CKABLG'):
                    w(v,f'a{ka}{se}{na}{o}',build(ka,Zs[0],SE[se],na,o))

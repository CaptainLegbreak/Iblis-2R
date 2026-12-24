import sys
# usage: gen_msgval.py VA FINAL FORM(clone|make) PAYLOADFN(8D6F0|6B8F0) QWORD(0|1)
va,fin,form,pfn,q=sys.argv[1:6]
pname={'8D6F0':'Payload_1412F4B00','6B8F0':'Payload_1410B91F0'}[pfn]
qf='    unsigned long long nValue;              // 0x58\n' if q=='1' else ''
poff='0x60' if q=='1' else '0x58'
qc='    pTo->nValue = pFrom->nValue;\n' if q=='1' else ''
s=f'''extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern void* g_0000000{fin}[];   // 0x0000000{fin}

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct {pname}
{{
    void* aData[2];

    {pname}(const {pname}& other);   // 0x00000001400{pfn}
}};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{{
    (void)nSize;
    return pWhere;
}}

struct Message_1410F2100
{{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
}};

void sub_00000001410F2100(Message_1410F2100* pThis, const Message_1410F2100* pOther);   // 0x00000001410F2100

struct Value_141118C70
{{
    void Assign(const Value_141118C70* pOther);   // 0x0000000141118C70

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
}};

struct Bound_{va}
{{
    unsigned long long nId;                 // 0x00
    Message_1410F2100 tObject;              // 0x08
    Value_141118C70 tValue;                 // 0x30
{qf}    {pname} tPayload;             // {poff}
}};
struct Event{va}
{{
    void** pVTable;                         // 0x00
    Bound_{va} tBound;                 // 0x08
}};

__forceinline void CopyBound_{va}(Bound_{va}* pTo, const Bound_{va}* pFrom)
{{
    pTo->nId = pFrom->nId;
    Message_1410F2100* pMessage = &pTo->tObject;
    pMessage->pVtbl = g_00000001416DE220;
    pMessage->pMetadata = nullptr;
    pMessage->nCachedSize = 0;
    pMessage->n18 = 0;
    pMessage->n1C = 0;
    pMessage->n20 = 0;
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    sub_00000001410F2100(pMessage, &pFrom->tObject);
    Value_141118C70* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416E0F88;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->Assign(&pFrom->tValue);
{qc}    new (&pTo->tPayload) {pname}(pFrom->tPayload);
}}

'''
if form=='clone':
    s+=f'''// Copies the callable into pWhere: the id, the message, the held value and the payload, then sets the final vtable.
// 0x0000000{va}
Event{va}* sub_0000000{va}(const Event{va}* pThis, Event{va}* pWhere)
{{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_{va}(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_0000000{fin};
    return pWhere;
}}
'''
else:
    s+=f'''// Constructor from the bound values: copies the id, the message, the held value and the payload, then sets the final vtable.
// 0x0000000{va}
Event{va}* sub_0000000{va}(Event{va}* pEvent, const Bound_{va}* pSource)
{{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_{va}(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000{fin};
    return pEvent;
}}
'''
open(f'/home/claude/iblis-2r/work/{va}/candidate.cpp','w').write(s)

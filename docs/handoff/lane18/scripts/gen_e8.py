import sys
# gen_e8.py VA FORM(make|clone) PAYLOADFN(6B8F0|8D6F0) DECEVARIANT
va,form,pfn,var=sys.argv[1:5]
pname={'8D6F0':'Payload_1412F4B00','6B8F0':'Payload_1410B91F0'}[pfn]
zero={'plain':'''    pMessage->p10 = nullptr;
    pMessage->p18 = nullptr;
    pMessage->p20 = nullptr;
    pMessage->p28 = nullptr;
    pMessage->p30 = nullptr;
''','memlast':'''    pMessage->p10 = nullptr;
    pMessage->p18 = nullptr;
    pMessage->p20 = nullptr;
    pMessage->p28 = nullptr;
    memset(&pMessage->p30, 0, sizeof(pMessage->p30));
'''}[var]
s=f'''extern "C" void* memset(void*, int, unsigned long long);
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
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F1B08[];   // 0x00000001416F1B08
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416CFD90[];   // 0x00000001416CFD90

struct Message_14118C940
{{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30

    void Assign(const Message_14118C940* pFrom);   // 0x000000014118C940
}};

struct Message_1410F1350
{{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    char unk0x1C[0x30 - 0x1C];

    void CopyFrom(const Message_1410F1350* pFrom);   // 0x00000001410F1350
}};

struct Bound_{va}
{{
    {pname} tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Message_14118C940 tFirst;               // 0x28
    Message_1410F1350 tSecond;              // 0x60
    void* pTail;                            // 0x90
}};
struct Event_{va}
{{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_{va} tBound;                 // 0x10
}};
struct Source_{va}
{{
    unsigned long long nId;                 // 0x00
    Bound_{va} tBound;                 // 0x08
}};

__forceinline void CopyBound_{va}(Bound_{va}* pTo, const Bound_{va}* pFrom)
{{
    new (&pTo->tPayload) {pname}(pFrom->tPayload);
    Message_14118C940* pMessage = &pTo->tFirst;
    pMessage->pVtbl = g_00000001416F1B08;
    pMessage->pMetadata = nullptr;
{zero}    pMessage->Assign(&pFrom->tFirst);
    Message_1410F1350* pSecond = &pTo->tSecond;
    pSecond->pVtbl = g_00000001416DE3E8;
    pSecond->pMetadata = nullptr;
    pSecond->nCachedSize = 0;
    pSecond->n18 = 0;
    memset(pSecond->aHasBits, 0, sizeof(pSecond->aHasBits));
    pSecond->CopyFrom(&pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}}

'''
if form=='make':
    s+=f'''// Constructor from the bound values: copies the id, the payload, both messages and a pointer, then sets the final vtable.
// 0x0000000{va}
Event_{va}* sub_0000000{va}(Event_{va}* pEvent, const Source_{va}* pSource)
{{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_{va}(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416CFD90;
    return pEvent;
}}
'''
else:
    s+=f'''// Copies the callable into pWhere: the id, the payload, both messages and a pointer, then sets the final vtable.
// 0x0000000{va}
Event_{va}* sub_0000000{va}(const Event_{va}* pThis, Event_{va}* pWhere)
{{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_{va}(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416CFD90;
    return pWhere;
}}
'''
open(f'/home/claude/iblis-2r/work/{va}/candidate.cpp','w').write(s)

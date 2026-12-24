extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Message_1410F1350
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    char unk0x1C[0x20 - 0x1C];

    void MergeFrom(const Message_1410F1350* pFrom);   // 0x00000001410F1350
};
struct Message_1410F2100
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1410F2100* pFrom);   // 0x00000001410F2100
};
struct Member_14109A090
{
    void* aData[0x40 / 8];

    Member_14109A090(const Member_14109A090& other);   // 0x000000014109A090
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D2608[];   // 0x00000001416D2608

struct Bound_14109B5D0
{
    Member_14109A090 tMember;               // 0x00
    unsigned long long aFirst[5];           // 0x40
    Message_1410F2100 tObject;              // 0x68
    Message_1410F1350 tValue;               // 0x90
    unsigned long long aSecond[5];          // 0xB0
    void* pTail;                            // 0xD8
};
struct Event14109B5D0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14109B5D0 tBound;                 // 0x10
};

__forceinline void CopyBound_14109B5D0(Bound_14109B5D0* pTo, const Bound_14109B5D0* pFrom)
{
    new (&pTo->tMember) Member_14109A090(pFrom->tMember);
    sub_000000014005CDB0((String_1400357E0*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    Message_1410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pMetadata = nullptr;
    pObject->nCachedSize = 0;
    pObject->n18 = 0;
    pObject->n1C = 0;
    pObject->n20 = 0;
    memset(pObject->aHasBits, 0, sizeof(pObject->aHasBits));
    pObject->MergeFrom(&pFrom->tObject);
    Message_1410F1350* pValue = &pTo->tValue;
    pValue->pVtbl = g_00000001416DE3E8;
    pValue->pMetadata = nullptr;
    pValue->nCachedSize = 0;
    pValue->n18 = 0;
    memset(pValue->aHasBits, 0, sizeof(pValue->aHasBits));
    pValue->MergeFrom(&pFrom->tValue);
    sub_000000014005CDB0((String_1400357E0*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the id, a member, a string, two messages, a second string and a pointer, then sets the final vtable.
// 0x000000014109B5D0
Event14109B5D0* sub_000000014109B5D0(const Event14109B5D0* pThis, Event14109B5D0* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_14109B5D0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D2608;
    return pWhere;
}

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Message_141175800
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    char unk0x1C[0x20 - 0x1C];

    void MergeFrom(const Message_141175800* pFrom);   // 0x0000000141175800
};
struct Message_1411765B0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1411765B0* pFrom);   // 0x00000001411765B0
};
struct Member_14111E7C0
{
    void* aData[0x40 / 8];

    Member_14111E7C0(const Member_14111E7C0& other);   // 0x000000014111E7C0
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BFBB8[];   // 0x00000001417BFBB8

struct Bound_14111FD00
{
    Member_14111E7C0 tMember;               // 0x00
    unsigned long long aFirst[5];           // 0x40
    Message_1411765B0 tObject;              // 0x68
    Message_141175800 tValue;               // 0x90
    unsigned long long aSecond[5];          // 0xB0
    void* pTail;                            // 0xD8
};
struct Event14111FD00
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14111FD00 tBound;                 // 0x10
};

__forceinline void CopyBound_14111FD00(Bound_14111FD00* pTo, const Bound_14111FD00* pFrom)
{
    new (&pTo->tMember) Member_14111E7C0(pFrom->tMember);
    sub_000000014005CDA0((String_140035890*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    Message_1411765B0* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pMetadata = nullptr;
    pObject->nCachedSize = 0;
    pObject->n18 = 0;
    pObject->n1C = 0;
    pObject->n20 = 0;
    memset(pObject->aHasBits, 0, sizeof(pObject->aHasBits));
    pObject->MergeFrom(&pFrom->tObject);
    Message_141175800* pValue = &pTo->tValue;
    pValue->pVtbl = g_00000001417CBD98;
    pValue->pMetadata = nullptr;
    pValue->nCachedSize = 0;
    pValue->n18 = 0;
    memset(pValue->aHasBits, 0, sizeof(pValue->aHasBits));
    pValue->MergeFrom(&pFrom->tValue);
    sub_000000014005CDA0((String_140035890*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the id, a member, a string, two messages, a second string and a pointer, then sets the final vtable.
// 0x000000014111FD00
Event14111FD00* sub_000000014111FD00(const Event14111FD00* pThis, Event14111FD00* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_14111FD00(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BFBB8;
    return pWhere;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416D1410[];   // 0x00000001416D1410

#pragma pack(push, 4)
struct Message_00000001410F2100
{
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)


struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Callable_141089D40
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Message_00000001410F2100 tObject;        // 0x10
    char unk0x34[0x38 - 0x34];
    Payload_1412F4B00 tPayload;             // 0x38
};

// Copies the callable into pWhere: the context, the object (starting empty) and the payload.
// 0x0000000141089D40
Callable_141089D40* sub_0000000141089D40(const Callable_141089D40* pThis, Callable_141089D40* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Message_00000001410F2100* pObject = &pWhere->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001410F2100*)(&pThis->tObject));
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->pVtbl = g_00000001416D1410;
    return pWhere;
}

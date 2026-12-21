extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BFD18[];   // 0x00000001417BFD18

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_0000000141175800; // 0x0000000141175800
struct Value_1410F4EE0
{
    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};
struct Message_0000000141175800
{
    void MergeFrom(const Message_0000000141175800& from); // 0x0000000141175800
};


__forceinline void CopyValue_141122780(Value_1410F4EE0* pTo, const Value_1410F4EE0* pFrom)
{
    pTo->pVtable = g_00000001417CBD98;
    pTo->pData = nullptr;
    pTo->nSize = 0;
    pTo->nCapacity = 0;
    memset(&pTo->nFlags, 0, sizeof(pTo->nFlags));
    reinterpret_cast<Message_0000000141175800*>(pTo)->MergeFrom(*reinterpret_cast<const Message_0000000141175800*>(pFrom));
}

struct Bound_141122780
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    unsigned long long aFirstText[5];       // 0x28  string: data 0x28, length 0x30
    Value_1410F4EE0 tFirst;                 // 0x50
    unsigned long long aSecondText[5];      // 0x70  string: data 0x70, length 0x78
    Value_1410F4EE0 tSecond;                // 0x98
    void* pExtra;                           // 0xB8
};

struct Callable_141122780
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141122780 tBound;                 // 0x10
};

__forceinline void CopyBound_141122780(Bound_141122780* pTo, const Bound_141122780* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0(pCount, &pFrom->nValue);
    sub_000000014005CDA0(pTo->aFirstText, (const void*)pFrom->aFirstText[0], pFrom->aFirstText[1]);
    CopyValue_141122780(&pTo->tFirst, &pFrom->tFirst);
    sub_000000014005CDA0(pTo->aSecondText, (const void*)pFrom->aSecondText[0], pFrom->aSecondText[1]);
    CopyValue_141122780(&pTo->tSecond, &pFrom->tSecond);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, two texts with their tracked values, and the
// pointer.
// 0x0000000141122780
Callable_141122780* sub_0000000141122780(const Callable_141122780* pThis, Callable_141122780* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_141122780(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BFD18;
    return pWhere;
}

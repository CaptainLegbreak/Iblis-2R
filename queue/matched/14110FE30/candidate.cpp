struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417BEAD8[];   // 0x00000001417BEAD8

#pragma pack(push, 4)
struct Message_00000001411765B0
{
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)


struct OptionalValue_14110FE30
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08
};

struct Bound_14110FE30
{
    unsigned long long nId;                 // 0x00
    Message_00000001411765B0 tObject;        // 0x08
    char unk0x2C[0x30 - 0x2C];
    unsigned long long aText[5];            // 0x30  string: data 0x30, length 0x38
    OptionalValue_14110FE30 tOptional;      // 0x58
    Payload_14113D830 tPayload;             // 0x68
};
struct Event14110FE30
{
    void** pVTable;                         // 0x00
    Bound_14110FE30 tBound;                 // 0x08
};

__forceinline void CopyOptional_14110FE30(OptionalValue_14110FE30* pTo, const OptionalValue_14110FE30* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        pTo->nValue = pFrom->nValue;
}

__forceinline void CopyBound_14110FE30(Bound_14110FE30* pTo, const Bound_14110FE30* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001411765B0* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001411765B0*)(&pFrom->tObject));
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    CopyOptional_14110FE30(&pTo->tOptional, &pFrom->tOptional);
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the object, a text, an optional value and the payload, then sets the final vtable.
// 0x000000014110FE30
Event14110FE30* sub_000000014110FE30(Event14110FE30* pEvent, const Bound_14110FE30* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14110FE30(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BEAD8;
    return pEvent;
}

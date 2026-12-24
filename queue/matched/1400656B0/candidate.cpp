// iblis: std:c++17
struct Step_1400893F0;
void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0

// A step that waits, by its id; it owns the callback under that id.
struct Handle_1400892B0
{
    int nId;                                // 0x00

    __forceinline Handle_1400892B0() : nId(0) {}
    __forceinline explicit Handle_1400892B0(int n) : nId(n) {}
    __forceinline Handle_1400892B0(Handle_1400892B0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    __forceinline ~Handle_1400892B0() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
    }
    __forceinline Handle_1400892B0& operator=(Handle_1400892B0&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_1400892B0 TakeNext();
    __forceinline Handle_1400892B0& Append(Handle_1400892B0&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_1400893F0
{
    char aCallback[0x28];                   // 0x00
    Handle_1400892B0 tNext;                 // 0x28
};
__forceinline Handle_1400892B0 Handle_1400892B0::TakeNext()
{
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    if (!pEntry)
        return Handle_1400892B0();
    Handle_1400892B0 tNext(static_cast<Handle_1400892B0&&>(pEntry->tNext));
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNext));
}
__forceinline Handle_1400892B0& Handle_1400892B0::Append(Handle_1400892B0&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_1400892B0&&>(tNew);
        return *this;
    }
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_1400893F0*)sub_00000001400893F0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


#pragma pack(push, 1)
struct Value_1400656B0
{
    char unk0x00[0x39];
    int nKind;                              // 0x39
};
#pragma pack(pop)
__declspec(noalias) Handle_1400892B0 sub_00000001404C5550(void* pValue);   // 0x00000001404C5550

struct Step_1400656B0
{
    Value_1400656B0* pValue;                // 0x00

    Handle_1400892B0 sub_00000001400656B0(Handle_1400892B0 tIn);
};

// 0x00000001400656B0
Handle_1400892B0 Step_1400656B0::sub_00000001400656B0(Handle_1400892B0 tIn)
{
    switch (pValue->nKind)
    {
    case 1:
    case 2:
    case 5:
    case 6:
    {
        Handle_1400892B0 tNew(sub_00000001404C5550(pValue));
        tNew.Append(tIn.TakeNext());
        return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNew));
    }
    case 0:
    case 3:
    case 4:
    case 7:
    case 8:
    default:
    {
        Handle_1400892B0 tNew(sub_00000001404C5550(pValue));
        tNew.Append(tIn.TakeNext());
        return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNew));
    }
    }
}

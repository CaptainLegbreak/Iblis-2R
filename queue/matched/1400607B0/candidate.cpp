// iblis: std:c++17
struct Step_14007A5A0;
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460

// A step that waits, by its id; it owns the callback under that id.
struct Handle_14007A460
{
    int nId;                                // 0x00

    __forceinline Handle_14007A460() : nId(0) {}
    __forceinline explicit Handle_14007A460(int n) : nId(n) {}
    __forceinline Handle_14007A460(Handle_14007A460&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    __forceinline ~Handle_14007A460() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
    }
    __forceinline Handle_14007A460& operator=(Handle_14007A460&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_14007A460 TakeNext();
    __forceinline Handle_14007A460& Append(Handle_14007A460&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_14007A5A0
{
    char aCallback[0x28];                   // 0x00
    Handle_14007A460 tNext;                 // 0x28
};
__forceinline Handle_14007A460 Handle_14007A460::TakeNext()
{
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    if (!pEntry)
        return Handle_14007A460();
    Handle_14007A460 tNext(static_cast<Handle_14007A460&&>(pEntry->tNext));
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tNext));
}
__forceinline Handle_14007A460& Handle_14007A460::Append(Handle_14007A460&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_14007A460&&>(tNew);
        return *this;
    }
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


#pragma pack(push, 1)
struct Value_1400607B0
{
    char unk0x00[0x39];
    int nKind;                              // 0x39
};
#pragma pack(pop)
__declspec(noalias) Handle_14007A460 sub_00000001404795D0(void* pValue);   // 0x00000001404795D0

struct Step_1400607B0
{
    Value_1400607B0* pValue;                // 0x00

    Handle_14007A460 sub_00000001400607B0(Handle_14007A460 tIn);
};

// 0x00000001400607B0
Handle_14007A460 Step_1400607B0::sub_00000001400607B0(Handle_14007A460 tIn)
{
    switch (pValue->nKind)
    {
    case 1:
    case 2:
    case 5:
    case 6:
    {
        Handle_14007A460 tNew(sub_00000001404795D0(pValue));
        tNew.Append(tIn.TakeNext());
        return Handle_14007A460(static_cast<Handle_14007A460&&>(tNew));
    }
    case 0:
    case 3:
    case 4:
    case 7:
    case 8:
    default:
    {
        Handle_14007A460 tNew(sub_00000001404795D0(pValue));
        tNew.Append(tIn.TakeNext());
        return Handle_14007A460(static_cast<Handle_14007A460&&>(tNew));
    }
    }
}

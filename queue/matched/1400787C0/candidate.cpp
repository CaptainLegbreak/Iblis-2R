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
    __forceinline int Detach() { const int nOld = nId; nId = 0; return nOld; }
    __forceinline Handle_14007A460(Handle_14007A460&& tOther) : nId(tOther.Detach()) {}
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


extern int g_0000000141C792B8;   // 0x0000000141C792B8
extern int g_0000000141C792BC;   // 0x0000000141C792BC
extern int g_0000000141DDF124;   // 0x0000000141DDF124
extern int g_0000000141DDF13C;   // 0x0000000141DDF13C

struct Step_1400787C0
{
    void* pVtbl;                            // 0x00
    int nRuns;                              // 0x08

    Handle_14007A460 sub_00000001400787C0(Handle_14007A460&& tFrom);
    __forceinline Handle_14007A460 Run(Handle_14007A460 tIn)
    {
        if (!nRuns++)
            return tIn;
        if (g_0000000141C792B8)
            g_0000000141DDF124 = 1;
        else if (g_0000000141C792BC)
            g_0000000141DDF13C = 1;
        return tIn.TakeNext();
    }
};

// Lets the first call go on at once; from the second on it asks for a restart and goes on with what was waiting.
// 0x00000001400787C0
Handle_14007A460 Step_1400787C0::sub_00000001400787C0(Handle_14007A460&& tFrom)
{
    return Run(static_cast<Handle_14007A460&&>(tFrom));
}

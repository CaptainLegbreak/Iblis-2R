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
    __forceinline int Detach() { const int nOld = nId; nId = 0; return nOld; }
    __forceinline Handle_1400892B0(Handle_1400892B0&& tOther) : nId(tOther.Detach()) {}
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


extern int g_0000000141D684C8;   // 0x0000000141D684C8
extern int g_0000000141D684CC;   // 0x0000000141D684CC
extern int g_0000000141ECE2FC;   // 0x0000000141ECE2FC
extern int g_0000000141ECE414;   // 0x0000000141ECE414

struct Step_140087610
{
    void* pVtbl;                            // 0x00
    int nRuns;                              // 0x08

    Handle_1400892B0 sub_0000000140087610(Handle_1400892B0&& tFrom);
    __forceinline Handle_1400892B0 Run(Handle_1400892B0 tIn)
    {
        if (!nRuns++)
            return tIn;
        if (g_0000000141D684C8)
            g_0000000141ECE2FC = 1;
        else if (g_0000000141D684CC)
            g_0000000141ECE414 = 1;
        return tIn.TakeNext();
    }
};

// Lets the first call go on at once; from the second on it asks for a restart and goes on with what was waiting.
// 0x0000000140087610
Handle_1400892B0 Step_140087610::sub_0000000140087610(Handle_1400892B0&& tFrom)
{
    return Run(static_cast<Handle_1400892B0&&>(tFrom));
}

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Handle_1404C5DA0
{
    int nId;    // 0x00
};

struct Entry_1404C5DA0
{
    unsigned char pad00[0x28];
    int nNext;    // 0x28
};

struct Pending_1404C5DA0
{
    unsigned long long a;
    unsigned long long b;
    unsigned long long c;
};

Entry_1404C5DA0* sub_00000001400893F0(int nId);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0
void sub_0000000140656060();   // 0x0000000140656060
int sub_00000001406CDBD0();   // 0x00000001406CDBD0
Handle_1404C5DA0* WINMAIN_ProcessCommandLine(Handle_1404C5DA0* pResult, void* pSource);   // 0x0000000140065200
Handle_1404C5DA0* sub_00000001404C5550(Handle_1404C5DA0* pResult, void* pSource);   // 0x00000001404C5550
extern Pending_1404C5DA0 g_0000000141D67B77;   // 0x0000000141D67B77
extern bool g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern int g_0000000141D706AC;   // 0x0000000141D706AC

struct Owned_1404C5DA0
{
    int nId;
    __forceinline Owned_1404C5DA0(int n) : nId(n) {}
    __forceinline ~Owned_1404C5DA0() { sub_00000001400892B0(nId); }
    __forceinline void TakeFrom(int& nOther)
    {
        int nTaken = nOther;
        nOther = 0;
        sub_00000001400892B0(nId);
        nId = nTaken;
    }
};

class Screen_1404C5DA0
{
public:
    void* pVtbl;      // 0x00
    void* pSource;    // 0x08

    Handle_1404C5DA0 sub_00000001404C5DA0(Handle_1404C5DA0* pState);
};

// Takes over the state handle, resets the pending data, builds the next state chain for the
// current mode (1: from the command line, 2: 0x1404C5550, else none) and appends what the
// old state pointed to at the end of that chain.
// 0x00000001404C5DA0
Handle_1404C5DA0 Screen_1404C5DA0::sub_00000001404C5DA0(Handle_1404C5DA0* pState)
{
    Owned_1404C5DA0 tState(pState->nId);
    pState->nId = 0;
    sub_0000000140656060();
    memset(&g_0000000141D67B77, 0, 24);
    g_0000000141EDADCC = !g_0000000141EBE4B7;
    sub_00000001406CDBD0();

    void* pFrom = pSource;
    Owned_1404C5DA0 tFirst(0);
    Handle_1404C5DA0 tTemp;
    switch (g_0000000141D706AC)
    {
    case 1:
        WINMAIN_ProcessCommandLine(&tTemp, pFrom);
        tFirst.nId = tTemp.nId;
        break;
    case 2:
        sub_00000001404C5550(&tTemp, pFrom);
        tFirst.nId = tTemp.nId;
        break;
    }

    Owned_1404C5DA0 tNext(0);
    Entry_1404C5DA0* pEntry = sub_00000001400893F0(tState.nId);
    if (pEntry)
        tNext.TakeFrom(pEntry->nNext);
    if (!tFirst.nId)
        tFirst.TakeFrom(tNext.nId);
    else
    {
        Entry_1404C5DA0* pLast = sub_00000001400893F0(tFirst.nId);
        while (pLast->nNext)
            pLast = sub_00000001400893F0(pLast->nNext);
        pLast->nNext = tNext.nId;
        tNext.nId = 0;
    }
    tNext.~Owned_1404C5DA0();
    Handle_1404C5DA0 tResult;
    tResult.nId = tFirst.nId;
    tFirst.nId = 0;
    return tResult;
}

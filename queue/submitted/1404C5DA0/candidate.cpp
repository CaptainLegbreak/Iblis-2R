// iblis: std:c++17
#include <string.h>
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


void sub_0000000140656060();   // 0x0000000140656060
int sub_00000001406CDBD0();   // 0x00000001406CDBD0
__declspec(noalias) Handle_1400892B0 sub_00000001404C5550(void* pValue);   // 0x00000001404C5550
__declspec(noalias) Handle_1400892B0 WINMAIN_ProcessCommandLine(void* pValue);   // 0x0000000140065200
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern int g_0000000141D706AC;   // 0x0000000141D706AC
struct Block_141D67B77 { unsigned char a[24]; };
extern Block_141D67B77 g_0000000141D67B77;   // 0x0000000141D67B77

struct Step_1404C5DA0
{
    void* pVtbl;                            // 0x00
    void* pValue;                           // 0x08

    Handle_1400892B0 sub_00000001404C5DA0(Handle_1400892B0&& tFrom);
    static __forceinline Handle_1400892B0 Begin(void* pValue)
    {
        switch (g_0000000141D706AC)
        {
        case 1:
            return WINMAIN_ProcessCommandLine(pValue);
        case 2:
            return sub_00000001404C5550(pValue);
        }
        return Handle_1400892B0();
    }
    __forceinline Handle_1400892B0 Run(Handle_1400892B0 tIn)
    {
        sub_0000000140656060();
        g_0000000141EDADCC = !g_0000000141EBE4B7;
        memset(&g_0000000141D67B77, 0, sizeof(g_0000000141D67B77));
        sub_00000001406CDBD0();
        Handle_1400892B0 tNew(Begin(pValue));
        tNew.Append(tIn.TakeNext());
        return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNew));
    }
};

// Clears what the last start left, starts what the mode asks for and puts what was waiting behind it.
// 0x00000001404C5DA0
Handle_1400892B0 Step_1404C5DA0::sub_00000001404C5DA0(Handle_1400892B0&& tFrom)
{
    return Run(static_cast<Handle_1400892B0&&>(tFrom));
}

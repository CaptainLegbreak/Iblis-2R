// iblis: std:c++17
#include <string.h>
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


void sub_00000001405E6730();   // 0x00000001405E6730
int sub_000000014065E1B0();   // 0x000000014065E1B0
__declspec(noalias) Handle_14007A460 sub_00000001404795D0(void* pValue);   // 0x00000001404795D0
__declspec(noalias) Handle_14007A460 WINMAIN_ProcessCommandLine(void* pValue);   // 0x0000000140060300
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern int g_0000000141C814A0;   // 0x0000000141C814A0
struct Block_141C78966 { unsigned char a[24]; };
extern Block_141C78966 g_0000000141C78966;   // 0x0000000141C78966

struct Step_140479E20
{
    void* pVtbl;                            // 0x00
    void* pValue;                           // 0x08

    Handle_14007A460 sub_0000000140479E20(Handle_14007A460&& tFrom);
    static __forceinline Handle_14007A460 Begin(void* pValue)
    {
        switch (g_0000000141C814A0)
        {
        case 1:
            return WINMAIN_ProcessCommandLine(pValue);
        case 2:
            return sub_00000001404795D0(pValue);
        }
        return Handle_14007A460();
    }
    __forceinline Handle_14007A460 Run(Handle_14007A460 tIn)
    {
        sub_00000001405E6730();
        g_0000000141DEBB2C = !g_0000000141DCF25F;
        memset(&g_0000000141C78966, 0, sizeof(g_0000000141C78966));
        sub_000000014065E1B0();
        Handle_14007A460 tNew(Begin(pValue));
        tNew.Append(tIn.TakeNext());
        return Handle_14007A460(static_cast<Handle_14007A460&&>(tNew));
    }
};

// Clears what the last start left, starts what the mode asks for and puts what was waiting behind it.
// 0x0000000140479E20
Handle_14007A460 Step_140479E20::sub_0000000140479E20(Handle_14007A460&& tFrom)
{
    return Run(static_cast<Handle_14007A460&&>(tFrom));
}

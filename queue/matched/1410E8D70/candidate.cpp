// Ported from D2R 93847 0x000000014177E5C0 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// Forwarder through the callback at +0x08: (context +0xA0, the two arguments, &+0x70, &+0x38, &+0x10). Written from
// the disassembly.

typedef void (*sub_00000001410E8D70_Callback)(void* pContext, void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth);

struct sub_00000001410E8D70_Self
{
    char _unk0x00[0x8];
    sub_00000001410E8D70_Callback pfCallback;        // +0x08
    unsigned char aFifth[0x28];                      // +0x10
    unsigned char aFourth[0x38];                     // +0x38
    unsigned char aThird[0x30];                      // +0x70
    void* pContext;                                  // +0xA0
};

// 0x00000001410E8D70
void sub_00000001410E8D70(sub_00000001410E8D70_Self* pSelf, void* pFirst, void* pSecond)
{
    pSelf->pfCallback(pSelf->pContext, pFirst, pSecond, pSelf->aThird, pSelf->aFourth, pSelf->aFifth);
}

// Source/D2BackendServices/BGS/BGSLoginCallback.cpp
// Forwarder: calls 0x141421F30 with the owner (+0x08), the member at +0x58, the three arguments and the member at +0x10.
// Written from the disassembly.

struct sub_00000001414235F0_Self
{
    char _unk0x00[0x8];
    void* pOwner;                                    // +0x08
    unsigned char aFirst[0x48];                      // +0x10
    unsigned char aSecond[0x8];                      // +0x58
};

void sub_0000000141421F30(void* pOwner, void* pSecond, void* pArg1, void* pArg2, void* pArg3, void* pFirst);   // 0x0000000141421F30

// 0x00000001414235F0
void sub_00000001414235F0(sub_00000001414235F0_Self* pSelf, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000141421F30(pSelf->pOwner, pSelf->aSecond, pArg1, pArg2, pArg3, pSelf->aFirst);
}

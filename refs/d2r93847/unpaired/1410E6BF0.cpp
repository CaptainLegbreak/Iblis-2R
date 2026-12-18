// Forwards to 0x141098B30 for the device at +0xD0 of the owner (+0x30) with the member at +0x68, a zero and the two
// arguments; returns the result pointer. Written from the disassembly.

struct sub_00000001410E6BF0_Owner
{
    char _unk0x00[0xD0];
    void* pDevice;                                   // +0xD0
};

struct sub_00000001410E6BF0_Object
{
    char _unk0x00[0x30];
    sub_00000001410E6BF0_Owner* pOwner;                     // +0x30
    char _unk0x38[0x68 - 0x38];
    void* pMember;                                   // +0x68
};

void sub_0000000141098B30(void* pDevice, void* pResult, void* pMember, int nZero, void* pArg, int nArg);   // 0x0000000141098B30

// 0x00000001410E6BF0
void* sub_00000001410E6BF0(sub_00000001410E6BF0_Object* pObject, void* pResult, void* pArg, int nArg)
{
    sub_0000000141098B30(pObject->pOwner->pDevice, pResult, pObject->pMember, 0, pArg, nArg);
    return pResult;
}

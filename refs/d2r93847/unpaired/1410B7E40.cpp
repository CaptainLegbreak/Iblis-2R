// Forwards to 0x141098B30 for the device at +0x80 of the owner (+0x20) with the member at +0x58, a zero and the two
// arguments; returns the result pointer. Written from the disassembly.

struct sub_00000001410B7E40_Owner
{
    char _unk0x00[0x80];
    void* pDevice;                                   // +0x80
};

struct sub_00000001410B7E40_Object
{
    char _unk0x00[0x20];
    sub_00000001410B7E40_Owner* pOwner;                     // +0x20
    char _unk0x28[0x58 - 0x28];
    void* pMember;                                   // +0x58
};

void sub_0000000141098B30(void* pDevice, void* pResult, void* pMember, int nZero, void* pArg, int nArg);   // 0x0000000141098B30

// 0x00000001410B7E40
void* sub_00000001410B7E40(sub_00000001410B7E40_Object* pObject, void* pResult, void* pArg, int nArg)
{
    sub_0000000141098B30(pObject->pOwner->pDevice, pResult, pObject->pMember, 0, pArg, nArg);
    return pResult;
}

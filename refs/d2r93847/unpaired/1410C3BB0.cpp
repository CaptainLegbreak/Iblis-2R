// Member returning by value: the +0x20 object's member 0x1410C3BE0 with the block at +0x38 and bit 2 of the flags at
// +0x274. Written from the disassembly.

struct sub_00000001410C3BB0_Result
{
    sub_00000001410C3BB0_Result(const sub_00000001410C3BB0_Result& tOther);   // declared only: built in place
    void* aData[2];
};

struct sub_00000001410C3BB0_Inner
{
    sub_00000001410C3BB0_Result sub_00000001410C3BE0(void* pBlock, bool bFlag);   // 0x00000001410C3BE0
};

struct sub_00000001410C3BB0_Self
{
    char _unk0x000[0x20];
    sub_00000001410C3BB0_Inner* pInner;                     // +0x20
    char _unk0x028[0x10];
    unsigned char aBlock[0x23C];                     // +0x38
    unsigned int dwFlags;                            // +0x274

    sub_00000001410C3BB0_Result sub_00000001410C3BB0();
};

// 0x00000001410C3BB0
sub_00000001410C3BB0_Result sub_00000001410C3BB0_Self::sub_00000001410C3BB0()
{
    return pInner->sub_00000001410C3BE0(aBlock, static_cast<bool>((dwFlags >> 2) & 1));
}

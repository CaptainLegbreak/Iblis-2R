// Member returning by value: the +0x30 object's member 0x1410F8460 with the block at +0x48 and bit 2 of the flags at
// +0x294. Written from the disassembly.

struct sub_00000001410EA570_Result
{
    sub_00000001410EA570_Result(const sub_00000001410EA570_Result& tOther);   // declared only: built in place
    void* aData[2];
};

struct sub_00000001410EA570_Inner
{
    sub_00000001410EA570_Result sub_00000001410F8460(void* pBlock, bool bFlag);   // 0x00000001410F8460
};

struct sub_00000001410EA570_Self
{
    char _unk0x000[0x30];
    sub_00000001410EA570_Inner* pInner;                     // +0x30
    char _unk0x038[0x10];
    unsigned char aBlock[0x24C];                     // +0x48
    unsigned int dwFlags;                            // +0x294

    sub_00000001410EA570_Result sub_00000001410EA570();
};

// 0x00000001410EA570
sub_00000001410EA570_Result sub_00000001410EA570_Self::sub_00000001410EA570()
{
    return pInner->sub_00000001410F8460(aBlock, static_cast<bool>((dwFlags >> 2) & 1));
}

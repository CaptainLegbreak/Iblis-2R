// Clears flag 0x10 in the 16-bit flags at +0x14.

struct sub_00000001407ECDA0_Object
{
    char unk0x00[0x14];
    unsigned short wFlags;          // +0x14
};

// 0x00000001407ECDA0
void sub_00000001407ECDA0(sub_00000001407ECDA0_Object* pObject)
{
    pObject->wFlags &= ~0x10;
}

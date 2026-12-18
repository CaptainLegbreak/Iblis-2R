// Getter that refreshes the object first (0x140ED70A0) when its flag at +0x171 is set, then returns the address of
// the member at +0x10. Written from the disassembly.

struct sub_0000000140ED70A0_Object
{
    char _unk0x00[0x10];
    unsigned char aMember10[0x10];                     // +0x10
    char _unk0x20[0x151];
    bool bDirty;                                     // +0x171
};

void sub_0000000140ED70A0(sub_0000000140ED70A0_Object* pObject);   // 0x0000000140ED70A0

// 0x0000000140ED68F0
unsigned char* sub_0000000140ED68F0(sub_0000000140ED70A0_Object* pObject)
{
    if (pObject->bDirty)
    {
        sub_0000000140ED70A0(pObject);
    }

    return pObject->aMember10;
}

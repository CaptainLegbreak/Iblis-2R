// Toggles the flag at +0x40.

struct sub_0000000140C9A5F0_Object
{
    char unk0x00[0x40];
    bool bFlag;                     // +0x40
};

// 0x0000000140C9A5F0
void sub_0000000140C9A5F0(sub_0000000140C9A5F0_Object* pObject)
{
    pObject->bFlag = !pObject->bFlag;
}

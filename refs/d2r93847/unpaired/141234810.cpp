// Releases the held object through 0x141234840 (with "its flag at +0x651 is clear") and clears the pointer.
// Written from the disassembly.

struct sub_0000000141234810_Object
{
    char _unk0x000[0x651];
    bool bFlag;                                      // +0x651
};

struct sub_0000000141234810_Holder
{
    sub_0000000141234810_Object* pObject;            // +0x00
};

void sub_0000000141234840(sub_0000000141234810_Object* pObject, bool bClear);   // 0x0000000141234840

// 0x0000000141234810
void sub_0000000141234810(sub_0000000141234810_Holder* pHolder)
{
    if (pHolder->pObject)
    {
        sub_0000000141234840(pHolder->pObject, !pHolder->pObject->bFlag);
        pHolder->pObject = nullptr;
    }
}

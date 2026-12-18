// True when the int at +0x10C is non-zero.

struct sub_00000001413BDDF0_Object
{
    char _unk0x000[0x10C];
    int nField10C;                                   // +0x10C
};

// 0x00000001413BDDF0
bool sub_00000001413BDDF0(const sub_00000001413BDDF0_Object* pObject)
{
    return pObject->nField10C != 0;
}

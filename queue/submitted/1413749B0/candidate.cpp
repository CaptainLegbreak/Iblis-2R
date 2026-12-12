// Accessor shape read from the disassembly.

struct sub_00000001413749B0_Object
{
    char unk0x00[0xC8];
    int field;    // +0xC8
};

// 0x00000001413749B0
bool sub_00000001413749B0(sub_00000001413749B0_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

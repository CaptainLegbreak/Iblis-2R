// Accessor shape read from the disassembly.

struct sub_00000001413749D0_Object
{
    char unk0x00[0xD0];
    int field;    // +0xD0
};

// 0x00000001413749D0
bool sub_00000001413749D0(sub_00000001413749D0_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

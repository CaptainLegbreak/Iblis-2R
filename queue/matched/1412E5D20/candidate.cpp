// Accessor shape read from the disassembly.

struct sub_00000001412E5D20_Object
{
    char unk0x00[0xD8];
    int field;    // +0xC8
};

// 0x00000001412E5D20
bool sub_00000001412E5D20(sub_00000001412E5D20_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

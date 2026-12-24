// Accessor shape read from the disassembly.

struct sub_00000001412E5D00_Object
{
    char unk0x00[0xD0];
    int field;    // +0xD0
};

// 0x00000001412E5D00
bool sub_00000001412E5D00(sub_00000001412E5D00_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

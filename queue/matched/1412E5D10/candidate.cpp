// Accessor shape read from the disassembly.

struct sub_00000001412E5D10_Object
{
    char unk0x00[0xD4];
    int field;    // +0xCC
};

// 0x00000001412E5D10
bool sub_00000001412E5D10(sub_00000001412E5D10_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

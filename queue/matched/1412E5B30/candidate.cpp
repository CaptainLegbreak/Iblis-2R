// Accessor shape read from the disassembly.

struct sub_00000001412E5B30_Object
{
    char unk0x00[0xDC];
    int field;    // +0xD4
};

// 0x00000001412E5B30
bool sub_00000001412E5B30(sub_00000001412E5B30_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

// Accessor shape read from the disassembly.

struct sub_00000001412E5B50_Object
{
    char unk0x00[0xE0];
    int field;    // +0xD8
};

// 0x00000001412E5B50
bool sub_00000001412E5B50(sub_00000001412E5B50_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

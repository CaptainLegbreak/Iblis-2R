// Accessor shape read from the disassembly.

struct sub_00000001413747E0_Object
{
    char unk0x00[0xD4];
    int field;    // +0xD4
};

// 0x00000001413747E0
bool sub_00000001413747E0(sub_00000001413747E0_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

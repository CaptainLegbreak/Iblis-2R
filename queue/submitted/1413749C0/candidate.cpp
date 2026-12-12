// Accessor shape read from the disassembly.

struct sub_00000001413749C0_Object
{
    char unk0x00[0xCC];
    int field;    // +0xCC
};

// 0x00000001413749C0
bool sub_00000001413749C0(sub_00000001413749C0_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}

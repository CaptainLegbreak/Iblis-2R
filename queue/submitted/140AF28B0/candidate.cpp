// Accessor shape read from the disassembly.

struct sub_0000000140AF28B0_Object
{
    char unk0x00[0xC];
    int field;    // +0xC
};

// 0x0000000140AF28B0
bool sub_0000000140AF28B0(sub_0000000140AF28B0_Object* pObject)
{
    return pObject->field > 0;
}

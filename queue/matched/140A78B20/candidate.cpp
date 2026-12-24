// Accessor shape read from the disassembly.

struct sub_0000000140A78B20_Object
{
    char unk0x00[0xC];
    int field;    // +0xC
};

// 0x0000000140A78B20
bool sub_0000000140A78B20(sub_0000000140A78B20_Object* pObject)
{
    return pObject->field > 0;
}

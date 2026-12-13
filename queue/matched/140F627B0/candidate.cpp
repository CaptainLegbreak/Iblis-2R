// Accessor shape read from the disassembly.

struct sub_0000000140F627B0_Object
{
    char unk0x00[0x78];
    int field;    // +0x78
};

// 0x0000000140F627B0
bool sub_0000000140F627B0(sub_0000000140F627B0_Object* pObject)
{
    return pObject->field != 0;
}

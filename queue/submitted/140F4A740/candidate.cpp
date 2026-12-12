// Accessor shape read from the disassembly.

struct sub_0000000140F4A740_Object
{
    char unk0x00[0x1C8];
    char aField[1];    // +0x1C8
};

// 0x0000000140F4A740
char* sub_0000000140F4A740(sub_0000000140F4A740_Object* pObject)
{
    return pObject->aField;
}

// Accessor shape read from the disassembly.

struct sub_0000000140EFFE60_Object
{
    char unk0x00[0x48];
    int field;    // +0x48
};

// 0x0000000140EFFE60
bool sub_0000000140EFFE60(sub_0000000140EFFE60_Object* pObject)
{
    return pObject->field == 0;
}

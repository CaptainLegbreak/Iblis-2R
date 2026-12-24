// Accessor shape read from the disassembly.

struct sub_0000000140AD2F10_Object
{
    char unk0x00[0xD8];
    char field;    // +0xD8
};

// 0x0000000140AD2F10
bool sub_0000000140AD2F10(sub_0000000140AD2F10_Object* pObject)
{
    return pObject->field == 0;
}

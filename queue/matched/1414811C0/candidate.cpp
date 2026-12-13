// Accessor shape read from the disassembly.

struct sub_00000001414811C0_Object
{
    char unk0x00[0x80];
    char aField[1];    // +0x80
};

// 0x00000001414811C0
char* sub_00000001414811C0(sub_00000001414811C0_Object* pObject)
{
    return pObject->aField;
}

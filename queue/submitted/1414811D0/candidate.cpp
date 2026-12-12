// Accessor shape read from the disassembly.

struct sub_00000001414811D0_Object
{
    char unk0x00[0xD8];
    char aField[1];    // +0xD8
};

// 0x00000001414811D0
char* sub_00000001414811D0(sub_00000001414811D0_Object* pObject)
{
    return pObject->aField;
}

// Accessor shape read from the disassembly.

struct sub_00000001413F2B70_Object
{
    char unk0x00[0x80];
    char aField[1];    // +0x80
};

// 0x00000001413F2B70
char* sub_00000001413F2B70(sub_00000001413F2B70_Object* pObject)
{
    return pObject->aField;
}

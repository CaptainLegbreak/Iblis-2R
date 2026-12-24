// Accessor shape read from the disassembly.

struct sub_0000000140EC6410_Object
{
    char unk0x00[0x1C8];
    char aField[1];    // +0x1C8
};

// 0x0000000140EC6410
char* sub_0000000140EC6410(sub_0000000140EC6410_Object* pObject)
{
    return pObject->aField;
}

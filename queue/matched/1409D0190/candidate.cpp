// Accessor shape read from the disassembly.

struct sub_00000001409D0190_Object
{
    char unk0x00[0xC0];
    char aField[1];    // +0xC0
};

// 0x00000001409D0190
char* sub_00000001409D0190(sub_00000001409D0190_Object* pObject)
{
    return pObject->aField;
}

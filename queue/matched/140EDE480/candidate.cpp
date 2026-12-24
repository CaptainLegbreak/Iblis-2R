// Accessor shape read from the disassembly.

struct sub_0000000140EDE480_Object
{
    char unk0x00[0x78];
    int field;    // +0x78
};

// 0x0000000140EDE480
bool sub_0000000140EDE480(sub_0000000140EDE480_Object* pObject)
{
    return pObject->field != 0;
}

// Accessor shape read from the disassembly.

struct sub_0000000140E88500_Object
{
    char unk0x00[0x20];
    int field;    // +0x20
};

// 0x0000000140E88500
bool sub_0000000140E88500(sub_0000000140E88500_Object* pObject)
{
    return pObject->field == 0;
}

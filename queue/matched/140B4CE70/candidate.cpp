// Accessor shape read from the disassembly.

struct sub_0000000140B4CE70_Object
{
    char unk0x00[0xD8];
    char field;    // +0xD8
};

// 0x0000000140B4CE70
bool sub_0000000140B4CE70(sub_0000000140B4CE70_Object* pObject)
{
    return pObject->field == 0;
}

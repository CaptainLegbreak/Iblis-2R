// Accessor shape read from the disassembly.

struct sub_00000001412FE900_Object
{
    char unk0x00[0x40];
    int field;    // +0x40
};

// 0x00000001412FE900
bool sub_00000001412FE900(sub_00000001412FE900_Object* pObject)
{
    return pObject->field != -1;
}

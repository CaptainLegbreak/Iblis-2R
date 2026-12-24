// Accessor shape read from the disassembly.

struct sub_00000001412FE910_Object
{
    char unk0x00[0xBD];
    bool field;    // +0xBD
};

// 0x00000001412FE910
bool sub_00000001412FE910(sub_00000001412FE910_Object* pObject)
{
    return pObject->field;
}

// Accessor shape read from the disassembly.

struct sub_0000000141500A50_Object
{
    char unk0x00[0x100];
    bool field;    // +0x100
};

// 0x0000000141500A50
bool sub_0000000141500A50(sub_0000000141500A50_Object* pObject)
{
    return pObject->field;
}

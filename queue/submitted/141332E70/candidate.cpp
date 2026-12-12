// Accessor shape read from the disassembly.

struct sub_0000000141332E70_Object
{
    char unk0x00[0x88];
    bool field;    // +0x88
};

// 0x0000000141332E70
bool sub_0000000141332E70(sub_0000000141332E70_Object* pObject)
{
    return pObject->field;
}

// Accessor shape read from the disassembly.

struct sub_0000000140ED91F0_Object
{
    char unk0x00[0x98];
    bool field;    // +0x98
};

// 0x0000000140ED91F0
bool sub_0000000140ED91F0(sub_0000000140ED91F0_Object* pObject)
{
    return pObject->field;
}

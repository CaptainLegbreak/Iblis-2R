// Accessor shape read from the disassembly.

struct sub_0000000141472410_Object
{
    char unk0x00[0x100];
    bool field;    // +0x100
};

// 0x0000000141472410
bool sub_0000000141472410(sub_0000000141472410_Object* pObject)
{
    return pObject->field;
}

// Accessor shape read from the disassembly.

struct sub_0000000140D5ABD0_Object
{
    char unk0x00[0x118];
    void* field;    // +0x118
};

// 0x0000000140D5ABD0
bool sub_0000000140D5ABD0(sub_0000000140D5ABD0_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

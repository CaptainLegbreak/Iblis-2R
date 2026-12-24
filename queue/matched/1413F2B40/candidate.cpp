// Accessor shape read from the disassembly.

struct sub_00000001413F2B40_Object
{
    char unk0x00[0x158];
    bool field;    // +0x158
};

// 0x00000001413F2B40
bool sub_00000001413F2B40(sub_00000001413F2B40_Object* pObject)
{
    return pObject->field;
}

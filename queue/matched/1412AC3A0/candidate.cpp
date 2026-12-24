// Accessor shape read from the disassembly.

struct sub_00000001412AC3A0_Object
{
    char unk0x00[0x88];
    bool field;    // +0x88
};

// 0x00000001412AC3A0
bool sub_00000001412AC3A0(sub_00000001412AC3A0_Object* pObject)
{
    return pObject->field;
}

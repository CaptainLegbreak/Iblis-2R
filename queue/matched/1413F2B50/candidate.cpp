// Accessor shape read from the disassembly.

struct sub_00000001413F2B50_Object
{
    char unk0x00[0x159];
    bool field;    // +0x159
};

// 0x00000001413F2B50
bool sub_00000001413F2B50(sub_00000001413F2B50_Object* pObject)
{
    return pObject->field;
}

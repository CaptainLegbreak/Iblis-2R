// Accessor shape read from the disassembly.

struct sub_0000000140D5ABB0_Object
{
    char unk0x00[0x110];
    void* field;    // +0x110
};

// 0x0000000140D5ABB0
bool sub_0000000140D5ABB0(sub_0000000140D5ABB0_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

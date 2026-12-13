// Accessor shape read from the disassembly.

struct sub_0000000140D5ABF0_Object
{
    char unk0x00[0x120];
    void* field;    // +0x120
};

// 0x0000000140D5ABF0
bool sub_0000000140D5ABF0(sub_0000000140D5ABF0_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

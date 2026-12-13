// Accessor shape read from the disassembly.

struct sub_0000000140D5AC00_Object
{
    char unk0x00[0x128];
    void* field;    // +0x128
};

// 0x0000000140D5AC00
bool sub_0000000140D5AC00(sub_0000000140D5AC00_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

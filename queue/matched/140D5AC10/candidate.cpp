// Accessor shape read from the disassembly.

struct sub_0000000140D5AC10_Object
{
    char unk0x00[0x130];
    void* field;    // +0x130
};

// 0x0000000140D5AC10
bool sub_0000000140D5AC10(sub_0000000140D5AC10_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

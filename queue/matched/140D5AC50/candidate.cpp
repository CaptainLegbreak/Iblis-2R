// Accessor shape read from the disassembly.

struct sub_0000000140D5AC50_Object
{
    char unk0x00[0x140];
    void* field;    // +0x140
};

// 0x0000000140D5AC50
bool sub_0000000140D5AC50(sub_0000000140D5AC50_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

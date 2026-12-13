// Accessor shape read from the disassembly.

struct sub_0000000140D5AC30_Object
{
    char unk0x00[0x138];
    void* field;    // +0x138
};

// 0x0000000140D5AC30
bool sub_0000000140D5AC30(sub_0000000140D5AC30_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

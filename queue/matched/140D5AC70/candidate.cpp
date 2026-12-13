// Accessor shape read from the disassembly.

struct sub_0000000140D5AC70_Object
{
    char unk0x00[0x150];
    void* field;    // +0x150
};

// 0x0000000140D5AC70
bool sub_0000000140D5AC70(sub_0000000140D5AC70_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

// Accessor shape read from the disassembly.

struct sub_0000000140CD6910_Object
{
    char unk0x00[0x100];
    void* field;    // +0x100
};

// 0x0000000140CD6910
bool sub_0000000140CD6910(sub_0000000140CD6910_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

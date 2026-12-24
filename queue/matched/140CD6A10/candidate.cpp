// Accessor shape read from the disassembly.

struct sub_0000000140CD6A10_Object
{
    char unk0x00[0x150];
    void* field;    // +0x150
};

// 0x0000000140CD6A10
bool sub_0000000140CD6A10(sub_0000000140CD6A10_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

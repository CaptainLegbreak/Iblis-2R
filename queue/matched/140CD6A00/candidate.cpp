// Accessor shape read from the disassembly.

struct sub_0000000140CD6A00_Object
{
    char unk0x00[0x148];
    void* field;    // +0x148
};

// 0x0000000140CD6A00
bool sub_0000000140CD6A00(sub_0000000140CD6A00_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

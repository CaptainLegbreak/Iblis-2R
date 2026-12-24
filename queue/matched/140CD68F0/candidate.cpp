// Accessor shape read from the disassembly.

struct sub_0000000140CD68F0_Object
{
    char unk0x00[0xF8];
    void* field;    // +0xF8
};

// 0x0000000140CD68F0
bool sub_0000000140CD68F0(sub_0000000140CD68F0_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

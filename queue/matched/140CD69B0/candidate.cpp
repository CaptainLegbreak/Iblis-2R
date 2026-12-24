// Accessor shape read from the disassembly.

struct sub_0000000140CD69B0_Object
{
    char unk0x00[0x130];
    void* field;    // +0x130
};

// 0x0000000140CD69B0
bool sub_0000000140CD69B0(sub_0000000140CD69B0_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

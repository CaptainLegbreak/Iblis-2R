// Accessor shape read from the disassembly.

struct sub_0000000140CD69D0_Object
{
    char unk0x00[0x138];
    void* field;    // +0x138
};

// 0x0000000140CD69D0
bool sub_0000000140CD69D0(sub_0000000140CD69D0_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

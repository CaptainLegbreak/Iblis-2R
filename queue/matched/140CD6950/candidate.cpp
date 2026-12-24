// Accessor shape read from the disassembly.

struct sub_0000000140CD6950_Object
{
    char unk0x00[0x110];
    void* field;    // +0x110
};

// 0x0000000140CD6950
bool sub_0000000140CD6950(sub_0000000140CD6950_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

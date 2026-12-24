// Accessor shape read from the disassembly.

struct sub_0000000140CD5640_Object
{
    char unk0x00[0xD0];
    void* field;    // +0xD0
};

// 0x0000000140CD5640
bool sub_0000000140CD5640(sub_0000000140CD5640_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

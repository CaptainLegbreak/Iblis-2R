// Accessor shape read from the disassembly.

struct sub_0000000140D5AB50_Object
{
    char unk0x00[0xF8];
    void* field;    // +0xF8
};

// 0x0000000140D5AB50
bool sub_0000000140D5AB50(sub_0000000140D5AB50_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

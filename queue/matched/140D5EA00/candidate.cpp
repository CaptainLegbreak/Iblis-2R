// Accessor shape read from the disassembly.

struct sub_0000000140D5EA00_Object
{
    char unk0x00[0xC8];
    void* field;    // +0xC8
};

// 0x0000000140D5EA00
bool sub_0000000140D5EA00(sub_0000000140D5EA00_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

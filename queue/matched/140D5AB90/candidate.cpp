// Accessor shape read from the disassembly.

struct sub_0000000140D5AB90_Object
{
    char unk0x00[0x108];
    void* field;    // +0x108
};

// 0x0000000140D5AB90
bool sub_0000000140D5AB90(sub_0000000140D5AB90_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

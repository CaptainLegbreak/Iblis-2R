// Accessor shape read from the disassembly.

struct sub_0000000140D5AB70_Object
{
    char unk0x00[0x100];
    void* field;    // +0x100
};

// 0x0000000140D5AB70
bool sub_0000000140D5AB70(sub_0000000140D5AB70_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return true;
}

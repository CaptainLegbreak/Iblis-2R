// Accessor shape read from the disassembly.

struct sub_0000000140F84190_Object
{
    char unk0x00[0x48];
    int field;    // +0x48
};

// 0x0000000140F84190
bool sub_0000000140F84190(sub_0000000140F84190_Object* pObject)
{
    return pObject->field == 0;
}

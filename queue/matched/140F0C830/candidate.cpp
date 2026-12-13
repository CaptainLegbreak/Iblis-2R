// Accessor shape read from the disassembly.

struct sub_0000000140F0C830_Object
{
    char unk0x00[0x20];
    int field;    // +0x20
};

// 0x0000000140F0C830
bool sub_0000000140F0C830(sub_0000000140F0C830_Object* pObject)
{
    return pObject->field == 0;
}

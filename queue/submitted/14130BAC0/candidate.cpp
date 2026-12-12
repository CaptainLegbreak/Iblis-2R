// Accessor shape read from the disassembly.

struct sub_000000014130BAC0_Object
{
    char unk0x00[0x1E0];
    bool field;    // +0x1E0
};

// 0x000000014130BAC0
bool sub_000000014130BAC0(sub_000000014130BAC0_Object* pObject)
{
    return pObject->field;
}

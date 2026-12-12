// Accessor shape read from the disassembly.

struct sub_000000014138D800_Object
{
    char unk0x00[0x40];
    int field;    // +0x40
};

// 0x000000014138D800
bool sub_000000014138D800(sub_000000014138D800_Object* pObject)
{
    return pObject->field != -1;
}

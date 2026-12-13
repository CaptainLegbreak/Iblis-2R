// Accessor shape read from the disassembly.

struct sub_000000014138D810_Object
{
    char unk0x00[0xBD];
    bool field;    // +0xBD
};

// 0x000000014138D810
bool sub_000000014138D810(sub_000000014138D810_Object* pObject)
{
    return pObject->field;
}

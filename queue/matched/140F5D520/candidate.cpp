// Accessor shape read from the disassembly.

struct sub_0000000140F5D520_Object
{
    char unk0x00[0x98];
    bool field;    // +0x98
};

// 0x0000000140F5D520
bool sub_0000000140F5D520(sub_0000000140F5D520_Object* pObject)
{
    return pObject->field;
}

// Accessor shape read from the disassembly.

struct sub_000000014098F6F0_Object
{
    char unk0x00[0xE0];
    char aField[1];    // +0xE0
};

// 0x000000014098F6F0
char* sub_000000014098F6F0(sub_000000014098F6F0_Object* pObject)
{
    return pObject->aField;
}

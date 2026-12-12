// Accessor shape read from the disassembly.

struct sub_000000014135FDA0_Object
{
    char unk0x00[0xD0];
    unsigned char field;    // +0xD0
};

// 0x000000014135FDA0
void sub_000000014135FDA0(sub_000000014135FDA0_Object* pObject)
{
    pObject->field = 1;
}

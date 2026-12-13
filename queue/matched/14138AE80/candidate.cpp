// Accessor shape read from the disassembly.

struct sub_000000014138AE80_Object
{
    char unk0x00[0x2B1];
    unsigned char field;    // +0x2B1
};

// 0x000000014138AE80
void sub_000000014138AE80(sub_000000014138AE80_Object* pObject)
{
    pObject->field = 1;
}

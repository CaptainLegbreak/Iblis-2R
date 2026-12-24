// Accessor shape read from the disassembly.

struct sub_000000014099A830_Object
{
    char unk0x00[0x1A0];
    unsigned short field;    // +0x1A0
};

// 0x000000014099A830
unsigned short sub_000000014099A830(sub_000000014099A830_Object* pObject)
{
    return pObject->field;
}

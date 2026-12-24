// Clears flag 0x10 in the 16-bit flags at +0x14.

struct sub_000000014077BC80_Object
{
    char unk0x00[0x14];
    unsigned short wFlags;          // +0x14
};

// 0x000000014077BC80
void sub_000000014077BC80(sub_000000014077BC80_Object* pObject)
{
    pObject->wFlags &= ~0x10;
}

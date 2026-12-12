// Accessor shape read from the disassembly.

void sub_000000014145F710(void* a0);   // 0x000000014145F710

struct sub_0000000141449BB0_Object
{
    char unk0x00[0x50];
    char aMember[1];    // +0x50
};

// 0x0000000141449BB0
void sub_0000000141449BB0(sub_0000000141449BB0_Object* pObject)
{
    sub_000000014145F710(pObject->aMember);
}

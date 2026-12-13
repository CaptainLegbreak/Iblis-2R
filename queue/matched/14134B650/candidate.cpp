// Accessor shape read from the disassembly.

void sub_0000000141348CE0(void* a0);   // 0x0000000141348CE0

struct sub_000000014134B650_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014134B650
void sub_000000014134B650(sub_000000014134B650_Object* pObject)
{
    sub_0000000141348CE0(pObject->pInner);
}

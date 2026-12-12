// Accessor shape read from the disassembly.

void sub_0000000141347A30(void* a0);   // 0x0000000141347A30

struct sub_000000014134B5A0_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014134B5A0
void sub_000000014134B5A0(sub_000000014134B5A0_Object* pObject)
{
    sub_0000000141347A30(pObject->pInner);
}

// Accessor shape read from the disassembly.

void sub_0000000141087380(void* a0);   // 0x0000000141087380

struct sub_000000014108A080_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014108A080
void sub_000000014108A080(sub_000000014108A080_Object* pObject)
{
    sub_0000000141087380(pObject->pInner);
}

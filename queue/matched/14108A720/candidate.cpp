// Accessor shape read from the disassembly.

void sub_0000000141087170(void* a0);   // 0x0000000141087170

struct sub_000000014108A720_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014108A720
void sub_000000014108A720(sub_000000014108A720_Object* pObject)
{
    sub_0000000141087170(pObject->pInner);
}

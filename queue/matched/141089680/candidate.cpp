// Accessor shape read from the disassembly.

void sub_0000000141083D70(void* a0);   // 0x0000000141083D70

struct sub_0000000141089680_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000141089680
void sub_0000000141089680(sub_0000000141089680_Object* pObject)
{
    sub_0000000141083D70(pObject->pInner);
}

// Accessor shape read from the disassembly.

void sub_0000000140A6A000(void* a0);   // 0x0000000140A6A000

struct sub_0000000140A54CA0_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140A54CA0
void sub_0000000140A54CA0(sub_0000000140A54CA0_Object* pObject)
{
    sub_0000000140A6A000(pObject->pInner);
}

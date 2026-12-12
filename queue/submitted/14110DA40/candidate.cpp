// Accessor shape read from the disassembly.

void sub_0000000141108130(void* a0);   // 0x0000000141108130

struct sub_000000014110DA40_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014110DA40
void sub_000000014110DA40(sub_000000014110DA40_Object* pObject)
{
    sub_0000000141108130(pObject->pInner);
}

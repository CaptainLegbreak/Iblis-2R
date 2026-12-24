// Accessor shape read from the disassembly.

void sub_0000000140A69670(void* a0);   // 0x0000000140A69670

struct sub_0000000140A54C90_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140A54C90
void sub_0000000140A54C90(sub_0000000140A54C90_Object* pObject)
{
    sub_0000000140A69670(pObject->pInner);
}

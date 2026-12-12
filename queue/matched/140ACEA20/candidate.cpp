// Accessor shape read from the disassembly.

void sub_0000000140AE3400(void* a0);   // 0x0000000140AE3400

struct sub_0000000140ACEA20_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140ACEA20
void sub_0000000140ACEA20(sub_0000000140ACEA20_Object* pObject)
{
    sub_0000000140AE3400(pObject->pInner);
}

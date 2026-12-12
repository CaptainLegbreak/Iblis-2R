// Accessor shape read from the disassembly.

void sub_0000000140AE3D90(void* a0);   // 0x0000000140AE3D90

struct sub_0000000140ACEA30_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140ACEA30
void sub_0000000140ACEA30(sub_0000000140ACEA30_Object* pObject)
{
    sub_0000000140AE3D90(pObject->pInner);
}

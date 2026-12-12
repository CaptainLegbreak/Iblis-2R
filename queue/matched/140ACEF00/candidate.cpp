// Accessor shape read from the disassembly.

void sub_0000000140AE5580(void* a0);   // 0x0000000140AE5580

struct sub_0000000140ACEF00_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140ACEF00
void sub_0000000140ACEF00(sub_0000000140ACEF00_Object* pObject)
{
    sub_0000000140AE5580(pObject->pInner);
}

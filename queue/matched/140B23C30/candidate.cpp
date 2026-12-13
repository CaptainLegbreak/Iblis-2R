// Accessor shape read from the disassembly.

void sub_0000000140B237A0(void* a0);   // 0x0000000140B237A0

struct sub_0000000140B23C30_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140B23C30
void sub_0000000140B23C30(sub_0000000140B23C30_Object* pObject)
{
    sub_0000000140B237A0(pObject->pInner);
}

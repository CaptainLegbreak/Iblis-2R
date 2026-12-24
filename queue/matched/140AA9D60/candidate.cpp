// Accessor shape read from the disassembly.

void sub_0000000140AA98D0(void* a0);   // 0x0000000140AA98D0

struct sub_0000000140AA9D60_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140AA9D60
void sub_0000000140AA9D60(sub_0000000140AA9D60_Object* pObject)
{
    sub_0000000140AA98D0(pObject->pInner);
}

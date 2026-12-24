// Accessor shape read from the disassembly.

void sub_00000001413C42A0(void* a0);   // 0x00000001413C42A0

struct sub_00000001413C38C0_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x00000001413C38C0
void sub_00000001413C38C0(sub_00000001413C38C0_Object* pObject)
{
    sub_00000001413C42A0(pObject->pInner);
}

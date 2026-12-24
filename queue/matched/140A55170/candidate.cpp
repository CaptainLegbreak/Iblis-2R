// Accessor shape read from the disassembly.

void sub_0000000140A6B7F0(void* a0);   // 0x0000000140A6B7F0

struct sub_0000000140A55170_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140A55170
void sub_0000000140A55170(sub_0000000140A55170_Object* pObject)
{
    sub_0000000140A6B7F0(pObject->pInner);
}

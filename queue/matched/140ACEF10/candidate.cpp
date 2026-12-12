// Accessor shape read from the disassembly.

void sub_0000000140AE5AC0(void* a0);   // 0x0000000140AE5AC0

struct sub_0000000140ACEF10_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140ACEF10
void sub_0000000140ACEF10(sub_0000000140ACEF10_Object* pObject)
{
    sub_0000000140AE5AC0(pObject->pInner);
}

// Accessor shape read from the disassembly.

void sub_0000000140C264D0(void* a0, void* a1);   // 0x0000000140C264D0

struct sub_0000000140C27AB0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140C27AB0
void sub_0000000140C27AB0(sub_0000000140C27AB0_Object* pObject)
{
    sub_0000000140C264D0(pObject, pObject->pValue);
}

// Accessor shape read from the disassembly.

void sub_0000000141374A50(void* a0);   // 0x0000000141374A50

struct sub_0000000141376FB0_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000141376FB0
void sub_0000000141376FB0(sub_0000000141376FB0_Object* pObject)
{
    sub_0000000141374A50(pObject->pInner);
}

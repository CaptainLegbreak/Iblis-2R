// Accessor shape read from the disassembly.

void sub_00000001414528E0(void* a0);   // 0x00000001414528E0

struct sub_0000000141451F00_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000141451F00
void sub_0000000141451F00(sub_0000000141451F00_Object* pObject)
{
    sub_00000001414528E0(pObject->pInner);
}

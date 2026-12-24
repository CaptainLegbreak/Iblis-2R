// Accessor shape read from the disassembly.

void sub_0000000141323640(void* a0);   // 0x0000000141323640

struct sub_00000001412FF820_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x00000001412FF820
void sub_00000001412FF820(sub_00000001412FF820_Object* pObject)
{
    sub_0000000141323640(pObject->pInner);
}

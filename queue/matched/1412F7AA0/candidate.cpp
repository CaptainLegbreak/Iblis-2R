// Accessor shape read from the disassembly.

void sub_00000001412F7880(void* a0);   // 0x00000001412F7880

struct sub_00000001412F7AA0_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x00000001412F7AA0
void sub_00000001412F7AA0(sub_00000001412F7AA0_Object* pObject)
{
    sub_00000001412F7880(pObject->pInner);
}

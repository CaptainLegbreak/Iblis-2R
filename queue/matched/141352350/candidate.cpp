// Accessor shape read from the disassembly.

void sub_0000000141350C40(void* a0);   // 0x0000000141350C40

struct sub_0000000141352350_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000141352350
void sub_0000000141352350(sub_0000000141352350_Object* pObject)
{
    sub_0000000141350C40(pObject->pInner);
}

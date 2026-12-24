// Accessor shape read from the disassembly.

void sub_0000000140A6BD30(void* a0);   // 0x0000000140A6BD30

struct sub_0000000140A55180_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x0000000140A55180
void sub_0000000140A55180(sub_0000000140A55180_Object* pObject)
{
    sub_0000000140A6BD30(pObject->pInner);
}

// Accessor shape read from the disassembly.

void sub_0000000141350FC0(void* a0);   // 0x0000000141350FC0

struct sub_00000001413526B0_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x00000001413526B0
void sub_00000001413526B0(sub_00000001413526B0_Object* pObject)
{
    sub_0000000141350FC0(pObject->aMember);
}

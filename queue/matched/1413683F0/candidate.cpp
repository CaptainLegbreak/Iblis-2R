// Accessor shape read from the disassembly.

void sub_0000000141363E90(void* a0);   // 0x0000000141363E90

struct sub_00000001413683F0_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x00000001413683F0
void sub_00000001413683F0(sub_00000001413683F0_Object* pObject)
{
    sub_0000000141363E90(pObject->aMember);
}

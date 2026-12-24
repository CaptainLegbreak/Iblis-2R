// Accessor shape read from the disassembly.

void sub_00000001413D10D0(void* a0);   // 0x00000001413D10D0

struct sub_00000001413BB570_Object
{
    char unk0x00[0x50];
    char aMember[1];    // +0x50
};

// 0x00000001413BB570
void sub_00000001413BB570(sub_00000001413BB570_Object* pObject)
{
    sub_00000001413D10D0(pObject->aMember);
}

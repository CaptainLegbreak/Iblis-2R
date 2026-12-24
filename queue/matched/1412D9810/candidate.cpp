// Accessor shape read from the disassembly.

void sub_00000001412D78C0(void* a0);   // 0x00000001412D78C0

struct sub_00000001412D9810_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x00000001412D9810
void sub_00000001412D9810(sub_00000001412D9810_Object* pObject)
{
    sub_00000001412D78C0(pObject->aMember);
}

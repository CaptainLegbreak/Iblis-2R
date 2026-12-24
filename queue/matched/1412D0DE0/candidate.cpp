// Accessor shape read from the disassembly.

void sub_00000001412CFB20(void* a0);   // 0x00000001412CFB20

struct sub_00000001412D0DE0_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x00000001412D0DE0
void sub_00000001412D0DE0(sub_00000001412D0DE0_Object* pObject)
{
    sub_00000001412CFB20(pObject->aMember);
}

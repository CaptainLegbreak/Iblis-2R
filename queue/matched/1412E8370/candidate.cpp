// Accessor shape read from the disassembly.

void sub_00000001412E71A0(void* a0);   // 0x00000001412E71A0

struct sub_00000001412E8370_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x00000001412E8370
void sub_00000001412E8370(sub_00000001412E8370_Object* pObject)
{
    sub_00000001412E71A0(pObject->pInner);
}

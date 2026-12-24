// Accessor shape read from the disassembly.

void sub_00000001412CF7A0(void* a0);   // 0x00000001412CF7A0

struct sub_00000001412D0B00_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x00000001412D0B00
void sub_00000001412D0B00(sub_00000001412D0B00_Object* pObject)
{
    sub_00000001412CF7A0(pObject->pInner);
}

// Accessor shape read from the disassembly.

void OnDone(void* a0);   // 0x00000001412DE960

struct sub_00000001412DEEC0_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x00000001412DEEC0
void sub_00000001412DEEC0(sub_00000001412DEEC0_Object* pObject)
{
    OnDone(pObject->aMember);
}

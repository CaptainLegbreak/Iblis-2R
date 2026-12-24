// Accessor shape read from the disassembly.

void OnDone(void* a0, void* a1);   // 0x00000001412DCE90

struct sub_00000001412DD630_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x00000001412DD630
void sub_00000001412DD630(sub_00000001412DD630_Object* pObject, void** ppValue)
{
    OnDone(pObject->aMember, *ppValue);
}

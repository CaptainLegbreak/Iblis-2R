// Ported by tools/clone_port.py from the verified 0x00000001412D97E0 (sub_00000001412D97E0): the same code once relocations are masked.
// Accessor shape read from the disassembly.

struct sub_00000001412D97E0_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_00000001412D71D0(void* pMember, int nValue);   // 0x00000001412D71D0

// 0x00000001412D98A0
void sub_00000001412D98A0(sub_00000001412D97E0_Object* pObject, const int* pValue)
{
    return sub_00000001412D71D0(pObject->aMember, *pValue);
}

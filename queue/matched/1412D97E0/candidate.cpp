// Accessor shape read from the disassembly.

struct sub_00000001412D97E0_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_00000001412D7D10(void* pMember, int nValue);   // 0x00000001412D7D10

// 0x00000001412D97E0
void sub_00000001412D97E0(sub_00000001412D97E0_Object* pObject, const int* pValue)
{
    return sub_00000001412D7D10(pObject->aMember, *pValue);
}

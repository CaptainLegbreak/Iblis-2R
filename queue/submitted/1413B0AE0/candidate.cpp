// Accessor shape read from the disassembly.

struct sub_00000001413B0AE0_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_00000001413B0630(void* pMember, int nValue);   // 0x00000001413B0630

// 0x00000001413B0AE0
void sub_00000001413B0AE0(sub_00000001413B0AE0_Object* pObject, const int* pValue)
{
    return sub_00000001413B0630(pObject->aMember, *pValue);
}

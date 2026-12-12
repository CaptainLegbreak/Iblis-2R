// Accessor shape read from the disassembly.

struct sub_00000001413683C0_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000141363660(void* pMember, int nValue);   // 0x0000000141363660

// 0x00000001413683C0
void sub_00000001413683C0(sub_00000001413683C0_Object* pObject, const int* pValue)
{
    return sub_0000000141363660(pObject->aMember, *pValue);
}

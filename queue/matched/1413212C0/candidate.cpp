// Accessor shape read from the disassembly.

struct sub_00000001413212C0_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000141320E10(void* pMember, int nValue);   // 0x0000000141320E10

// 0x00000001413212C0
void sub_00000001413212C0(sub_00000001413212C0_Object* pObject, const int* pValue)
{
    return sub_0000000141320E10(pObject->aMember, *pValue);
}

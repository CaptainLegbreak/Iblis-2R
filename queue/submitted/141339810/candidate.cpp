// Forwards the member at +0x08 and the referenced value to sub_0000000141337F90.

struct sub_0000000141339810_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000141337F90(void* pMember, int nValue);   // 0x0000000141337F90

// 0x0000000141339810
void sub_0000000141339810(sub_0000000141339810_Object* pObject, const int* pValue)
{
    return sub_0000000141337F90(pObject->aMember, *pValue);
}

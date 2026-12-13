// Forwards the member at +0x08 and the referenced value to sub_0000000140C0F700.

struct sub_0000000140C10530_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000140C0F700(void* pMember, int nValue);   // 0x0000000140C0F700

// 0x0000000140C10530
void sub_0000000140C10530(sub_0000000140C10530_Object* pObject, const int* pValue)
{
    return sub_0000000140C0F700(pObject->aMember, *pValue);
}

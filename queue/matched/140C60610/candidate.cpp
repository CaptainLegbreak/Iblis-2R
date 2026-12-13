// Forwards the member at +0x08 and the referenced value to sub_0000000140C5F290.

struct sub_0000000140C60610_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000140C5F290(void* pMember, int nValue);   // 0x0000000140C5F290

// 0x0000000140C60610
void sub_0000000140C60610(sub_0000000140C60610_Object* pObject, const int* pValue)
{
    return sub_0000000140C5F290(pObject->aMember, *pValue);
}

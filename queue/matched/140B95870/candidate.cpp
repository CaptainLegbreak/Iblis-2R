// Forwards the member at +0x08 and the referenced value to sub_0000000140B94A40.

struct sub_0000000140B95870_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000140B94A40(void* pMember, int nValue);   // 0x0000000140B94A40

// 0x0000000140B95870
void sub_0000000140B95870(sub_0000000140B95870_Object* pObject, const int* pValue)
{
    return sub_0000000140B94A40(pObject->aMember, *pValue);
}

// Forwards the member at +0x08 and the referenced value to sub_0000000140322000.

struct sub_0000000140322870_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000140322000(void* pMember, int nValue);   // 0x0000000140322000

// 0x0000000140322870
void sub_0000000140322870(sub_0000000140322870_Object* pObject, const int* pValue)
{
    return sub_0000000140322000(pObject->aMember, *pValue);
}

// Forwards the member at +0x08 and the referenced value to sub_000000014036D450.

struct sub_000000014036DCC0_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_000000014036D450(void* pMember, int nValue);   // 0x000000014036D450

// 0x000000014036DCC0
void sub_000000014036DCC0(sub_000000014036DCC0_Object* pObject, const int* pValue)
{
    return sub_000000014036D450(pObject->aMember, *pValue);
}

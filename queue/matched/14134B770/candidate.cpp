// Forwards the member at +0x08 and the referenced value to sub_0000000141347860.

struct sub_000000014134B770_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000141347860(void* pMember, int nValue);   // 0x0000000141347860

// 0x000000014134B770
void sub_000000014134B770(sub_000000014134B770_Object* pObject, const int* pValue)
{
    return sub_0000000141347860(pObject->aMember, *pValue);
}

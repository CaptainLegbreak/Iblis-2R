// Runs 0x14178C000 on the member at +0x50 with the second argument, and returns the second argument.

struct sub_000000014178C1A0_Object
{
    char _unk0x00[0x50];
    char tMember;                                    // +0x50
};

void sub_000000014178C000(void* pMember, void* pValue);   // 0x000000014178C000

// 0x000000014178C1A0
void* sub_000000014178C1A0(sub_000000014178C1A0_Object* pObject, void* pValue)
{
    sub_000000014178C000(&pObject->tMember, pValue);
    return pValue;
}

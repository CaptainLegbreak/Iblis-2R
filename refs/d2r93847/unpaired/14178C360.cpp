// Runs 0x14178C000 on the member at +0xA0 with the second argument, and returns the second argument.

struct sub_000000014178C360_Object
{
    char _unk0x00[0xA0];
    char tMember;                                    // +0xA0
};

void sub_000000014178C000(void* pMember, void* pValue);   // 0x000000014178C000

// 0x000000014178C360
void* sub_000000014178C360(sub_000000014178C360_Object* pObject, void* pValue)
{
    sub_000000014178C000(&pObject->tMember, pValue);
    return pValue;
}

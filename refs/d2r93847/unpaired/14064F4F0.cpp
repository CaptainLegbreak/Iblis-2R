// Runs 0x14064DC20 on the member at +0x08 with the second argument, and returns the second argument.

struct sub_000000014064F4F0_Object
{
    char _unk0x00[0x08];
    char tMember;                                    // +0x08
};

void sub_000000014064DC20(void* pMember, void* pValue);   // 0x000000014064DC20

// 0x000000014064F4F0
void* sub_000000014064F4F0(sub_000000014064F4F0_Object* pObject, void* pValue)
{
    sub_000000014064DC20(&pObject->tMember, pValue);
    return pValue;
}

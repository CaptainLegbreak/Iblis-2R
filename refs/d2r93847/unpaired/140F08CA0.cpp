// Runs 0x140F04960 on the member at +0x08 with the second argument, and returns the second argument.

struct sub_0000000140F08CA0_Object
{
    char _unk0x00[0x08];
    char tMember;                                    // +0x08
};

void sub_0000000140F04960(void* pMember, void* pValue);   // 0x0000000140F04960

// 0x0000000140F08CA0
void* sub_0000000140F08CA0(sub_0000000140F08CA0_Object* pObject, void* pValue)
{
    sub_0000000140F04960(&pObject->tMember, pValue);
    return pValue;
}

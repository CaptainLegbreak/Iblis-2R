// D2Game missiles: whether the D2RCore-redirected check (original callee unknown) passes for the member at +0x08
// and the pointer the second argument holds.

struct sub_0000000140462740_Object
{
    char _unk0x00[0x08];
    char tMember;                                    // +0x08
};

int sub_000000014046274B_Unknown(void* pMember, void* pValue);

// 0x0000000140462740
bool sub_0000000140462740(sub_0000000140462740_Object* pObject, void** ppValue)
{
    return sub_000000014046274B_Unknown(&pObject->tMember, *ppValue) != 0;
}

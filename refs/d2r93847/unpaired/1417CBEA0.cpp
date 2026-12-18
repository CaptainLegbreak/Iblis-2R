// Forwards to 0x141800280 for the member at +0x20, with the last two arguments swapped.

struct sub_00000001417CBEA0_Object
{
    char _unk0x00[0x20];
    char tMember;                                    // +0x20
};

int sub_0000000141800280(void* pMember, void* pArg1, void* pArg2, int nArg4, void* pArg3);   // 0x0000000141800280

// 0x00000001417CBEA0
int sub_00000001417CBEA0(sub_00000001417CBEA0_Object* pObject, void* pArg1, void* pArg2, void* pArg3, int nArg4)
{
    return sub_0000000141800280(&pObject->tMember, pArg1, pArg2, nArg4, pArg3);
}

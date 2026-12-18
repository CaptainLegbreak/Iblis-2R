// Forwards its four arguments to 0x14116BC40 with the first one's member at +0x20 as the fifth.

struct sub_000000014116CF70_Object
{
    char _unk0x00[0x20];
    char tMember;                                    // +0x20
};

int sub_000000014116BC40(sub_000000014116CF70_Object* pObject, void* pArg1, void* pArg2, void* pArg3, void* pMember);   // 0x000000014116BC40

// 0x000000014116CF70
int sub_000000014116CF70(sub_000000014116CF70_Object* pObject, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_000000014116BC40(pObject, pArg1, pArg2, pArg3, &pObject->tMember);
}

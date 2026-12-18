// 0x000000014171EE40  when 0x141721DB0 accepts the call, hands the fourth argument to the member at +0x30
// D2R-only (bgs-sdk area, unidentified class).

struct sub_000000014171EE40_Member
{
    void sub_000000014171EB80(void* pArg);   // 0x000000014171EB80
};

struct sub_000000014171EE40_Object
{
    char _unk0x00[0x30];
    sub_000000014171EE40_Member tMember;               // +0x30
};

bool sub_0000000141721DB0(sub_000000014171EE40_Object* pObject, void* pArg1, void* pArg2);   // 0x0000000141721DB0

// 0x000000014171EE40
void sub_000000014171EE40(sub_000000014171EE40_Object* pObject, void* pArg1, void* pArg2, void* pArg3)
{
    if (sub_0000000141721DB0(pObject, pArg1, pArg2))
    {
        pObject->tMember.sub_000000014171EB80(pArg3);
    }
}

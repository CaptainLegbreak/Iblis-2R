// Runs the virtual at +0x30 of the members at +0x680 and +0x818, then 0x140856C70 on the object. Written from the
// disassembly.

struct sub_00000001408702E0_Member
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Virtual04(); virtual void Virtual05();
    virtual void Virtual06();
};

struct D2RLoadingStrc
{
    char _unk0x000[0x680];
    sub_00000001408702E0_Member tMember680;          // +0x680
    char _unk0x688[0x190];
    sub_00000001408702E0_Member tMember818;          // +0x818
};

void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

// 0x00000001408702E0
void sub_00000001408702E0(D2RLoadingStrc* pObject)
{
    pObject->tMember680.Virtual06();
    pObject->tMember818.Virtual06();
    sub_0000000140856C70(pObject);
}

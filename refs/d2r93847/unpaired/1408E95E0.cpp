// Runs Virtual1 of the member embedded at +0xB0, then 0x1408567F0 on the object.

struct sub_00000001408E95E0_Member
{
    virtual void Virtual0();
    virtual void Virtual1();
};

struct sub_00000001408E95E0_Object
{
    char _unk0x000[0xB0];
    sub_00000001408E95E0_Member tMember;             // +0xB0
};

void sub_00000001408567F0(sub_00000001408E95E0_Object* pObject);   // 0x00000001408567F0

// 0x00000001408E95E0
void sub_00000001408E95E0(sub_00000001408E95E0_Object* pObject)
{
    pObject->tMember.Virtual1();
    sub_00000001408567F0(pObject);
}

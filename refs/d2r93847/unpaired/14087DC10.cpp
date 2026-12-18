// Runs Virtual1 of the member embedded at +0x570, then 0x1408567F0 on the object.

struct sub_000000014087DC10_Member
{
    virtual void Virtual0();
    virtual void Virtual1();
};

struct sub_000000014087DC10_Object
{
    char _unk0x000[0x570];
    sub_000000014087DC10_Member tMember;                    // +0x570
};

void sub_00000001408567F0(sub_000000014087DC10_Object* pObject);   // 0x00000001408567F0

// 0x000000014087DC10
void sub_000000014087DC10(sub_000000014087DC10_Object* pObject)
{
    pObject->tMember.Virtual1();
    sub_00000001408567F0(pObject);
}

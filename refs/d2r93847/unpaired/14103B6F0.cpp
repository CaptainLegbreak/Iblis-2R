// Runs 0x14103C250 on the object, then 0x14103E270 on its member at +0x18 (tail call).

struct sub_000000014103B6F0_Object
{
    char _unk0x00[0x18];
    char tMember;                                    // +0x18
};

void sub_000000014103C250(sub_000000014103B6F0_Object* pObject);   // 0x000000014103C250
void sub_000000014103E270(void* pMember);   // 0x000000014103E270

// 0x000000014103B6F0
void sub_000000014103B6F0(sub_000000014103B6F0_Object* pObject)
{
    sub_000000014103C250(pObject);
    sub_000000014103E270(&pObject->tMember);
}

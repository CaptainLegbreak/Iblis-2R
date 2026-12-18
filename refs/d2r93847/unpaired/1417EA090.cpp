// Deletes the lock at +0x20 of the member at +0x10, then runs 0x140683110 on that member.

struct D2LogLockStrc;

struct sub_00000001417EA090_Member
{
    char _unk0x00[0x20];
    char tLock[0x8];                                 // +0x20 (D2LogLockStrc)
};

struct sub_00000001417EA090_Object
{
    char _unk0x00[0x10];
    sub_00000001417EA090_Member tMember;             // +0x10
};

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_0000000140683110(sub_00000001417EA090_Member* pMember);   // 0x0000000140683110

// 0x00000001417EA090
void sub_00000001417EA090(sub_00000001417EA090_Object* pObject)
{
    sub_00000001417EA090_Member* pMember = &pObject->tMember;
    sub_0000000140078D20_DeleteLock((D2LogLockStrc*)pMember->tLock);
    sub_0000000140683110(pMember);
}

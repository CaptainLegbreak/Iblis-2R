struct Owner_1408571F0;
void sub_00000001408571F0(Owner_1408571F0* pMember);   // 0x00000001408571F0
void Member_140079D20(char* pMember);   // 0x0000000140085E30
// iblis: differs this caller passes only the first argument
struct sub_000000014088AB50_List;
void sub_000000014088AB50(sub_000000014088AB50_List* pList);   // 0x000000014088AB50
struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pElement);   // 0x0000000140855A40
// 0x0000000140857140
void sub_0000000140857140(char* pThis)
{
    sub_00000001408571F0((Owner_1408571F0*)(pThis + 0x6C0));
    Member_140079D20(pThis + 0x698);
    sub_000000014088AB50((sub_000000014088AB50_List*)(pThis + 0x680));
    sub_0000000140855A40((Object_00000001409A2FA0*)(pThis + 0x5D0));
    sub_0000000140855A40((Object_00000001409A2FA0*)(pThis + 0x4C8));
    char* pEntry = pThis + 0x4C0;
    for (unsigned long long n = 4; n; --n)
    {
        pEntry -= 0x130;
        sub_00000001408571F0((Owner_1408571F0*)pEntry);
    }
}

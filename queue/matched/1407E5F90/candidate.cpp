struct Owner_1407E6040;
void sub_00000001407E6040(Owner_1407E6040* pMember);   // 0x00000001407E6040
void Member_14006EFD0(char* pMember);   // 0x0000000140077120
// iblis: differs this caller passes only the first argument
struct sub_00000001400C3E50_List;
void sub_00000001400C3E50(sub_00000001400C3E50_List* pList);   // 0x00000001400C3E50
struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pElement);   // 0x00000001407E4890
// 0x00000001407E5F90
void sub_00000001407E5F90(char* pThis)
{
    sub_00000001407E6040((Owner_1407E6040*)(pThis + 0x6C0));
    Member_14006EFD0(pThis + 0x698);
    sub_00000001400C3E50((sub_00000001400C3E50_List*)(pThis + 0x680));
    sub_00000001407E4890((Object_0000000140930360*)(pThis + 0x5D0));
    sub_00000001407E4890((Object_0000000140930360*)(pThis + 0x4C8));
    char* pEntry = pThis + 0x4C0;
    for (unsigned long long n = 4; n; --n)
    {
        pEntry -= 0x130;
        sub_00000001407E6040((Owner_1407E6040*)pEntry);
    }
}

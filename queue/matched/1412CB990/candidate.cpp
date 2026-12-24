void Member_14006EFD0(void* pMember);   // 0x0000000140077120
// iblis: differs called here as a member destructor with only the member's address; the other units pass three more arguments
void sub_0000000140063F50(void* pMember);   // 0x0000000140063F50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140B8F7D0(void* pMember);   // 0x0000000140B8F7D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Map_1412CC6E0;
void sub_00000001412CC6E0(Map_1412CC6E0* pMap);   // 0x00000001412CC6E0
void sub_00000001412CCB20(void* pMember);   // 0x00000001412CCB20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60

// Destructor body: destroys the members from the last to the first.
// 0x00000001412CB990
void sub_00000001412CB990(char* pThis)
{
    Member_14006EFD0(pThis + 0x110);
    sub_0000000140063F50(pThis + 0xF0);
    sub_0000000140B8F7D0(pThis + 0xD0);
    sub_00000001412CC6E0((Map_1412CC6E0*)(pThis + 0xB0));
    Member_14006EFD0(pThis + 0x90);
    sub_00000001412CCB20(pThis + 0x70);
    sub_00000001412CCB20(pThis + 0x50);
    sub_0000000141298C60((Owner_0000000141298C60*)(pThis + 0x38));
    sub_0000000141298C60((Owner_0000000141298C60*)(pThis + 0x28));
}

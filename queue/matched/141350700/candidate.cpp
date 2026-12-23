void Member_140079D20(void* pMember);   // 0x0000000140085E30
// iblis: differs called here as a member destructor with only the member's address; the other units pass three more arguments
void sub_0000000140069240(void* pMember);   // 0x0000000140069240
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140C0A4A0(void* pMember);   // 0x0000000140C0A4A0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Map_141351D90;
void sub_0000000141351D90(Map_141351D90* pMap);   // 0x0000000141351D90
void sub_0000000141351E60(void* pMember);   // 0x0000000141351E60
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210

// Destructor body: destroys the members from the last to the first.
// 0x0000000141350700
void sub_0000000141350700(char* pThis)
{
    Member_140079D20(pThis + 0x110);
    sub_0000000140069240(pThis + 0xF0);
    sub_0000000140C0A4A0(pThis + 0xD0);
    sub_0000000141351D90((Map_141351D90*)(pThis + 0xB0));
    Member_140079D20(pThis + 0x90);
    sub_0000000141351E60(pThis + 0x70);
    sub_0000000141351E60(pThis + 0x50);
    sub_000000014131F210((Owner_000000014131F210*)(pThis + 0x38));
    sub_000000014131F210((Owner_000000014131F210*)(pThis + 0x28));
}

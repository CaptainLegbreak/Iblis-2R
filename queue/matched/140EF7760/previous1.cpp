// Tears an object down member by member, last member first (each call destroys one member), and returns it.
void sub_0000000140EF58E0(void* pMember);   // 0x0000000140EF58E0
void sub_0000000140EF5A10(void* pMember);   // 0x0000000140EF5A10
void sub_0000000140EF5B40(void* pMember);   // 0x0000000140EF5B40
void sub_0000000140EF5C70(void* pMember);   // 0x0000000140EF5C70
void sub_0000000140EF5DA0(void* pMember);   // 0x0000000140EF5DA0
void sub_0000000140EF5ED0(void* pMember);   // 0x0000000140EF5ED0
void sub_0000000140EF6000(void* pMember);   // 0x0000000140EF6000
void sub_0000000140EF6130(void* pMember);   // 0x0000000140EF6130
void sub_0000000140EF6260(void* pMember);   // 0x0000000140EF6260
void sub_0000000140EF6390(void* pMember);   // 0x0000000140EF6390

// 0x0000000140EF7760
void* sub_0000000140EF7760(char* pThis)
{
    sub_0000000140EF58E0(pThis + 0x1BDA0);
    sub_0000000140EF5A10(pThis + 0x1B520);
    sub_0000000140EF5B40(pThis + 0x17C70);
    sub_0000000140EF5A10(pThis + 0x173F0);
    sub_0000000140EF5C70(pThis + 0x14D40);
    sub_0000000140EF5A10(pThis + 0x144C0);
    sub_0000000140EF5DA0(pThis + 0x11C10);
    sub_0000000140EF5DA0(pThis + 0xF360);
    sub_0000000140EF5A10(pThis + 0xEAE0);
    sub_0000000140EF5C70(pThis + 0xC430);
    sub_0000000140EF5ED0(pThis + 0xB2A0);
    sub_0000000140EF5A10(pThis + 0xAA20);
    sub_0000000140EF6000(pThis + 0x8570);
    sub_0000000140EF5A10(pThis + 0x7CF0);
    sub_0000000140EF6130(pThis + 0x4E40);
    sub_0000000140EF6130(pThis + 0x1F90);
    sub_0000000140EF5ED0(pThis + 0xE00);
    sub_0000000140EF6260(pThis + 0x680);
    sub_0000000140EF6390(pThis);
    return pThis;
}

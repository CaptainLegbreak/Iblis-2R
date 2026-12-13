extern void* g_0000000141794DC8[]; // 0x0000000141794DC8
void sub_000000014015BEE0(int nValue, bool bFlag); // 0x000000014015BEE0
void sub_0000000140CB8F20(char* pMember); // 0x0000000140CB8F20
void sub_0000000140085E30(char* pThis); // 0x0000000140085E30
// iblis: differs called as a member destructor here, with only the object
void sub_0000000140CA9F90(char* pMember); // 0x0000000140CA9F90
void sub_000000014066E3D0(char* pThis); // 0x000000014066E3D0

// 0x0000000140CBCB50
void sub_0000000140CBCB50(char* pThis)
{
    *(void***)pThis = g_0000000141794DC8;
    sub_000000014015BEE0(1, true);
    *(bool*)(pThis + 0x2E2) = false;
    sub_0000000140CB8F20(pThis + 0x208);
    sub_0000000140085E30(pThis + 0x1E0);
    sub_0000000140CA9F90(pThis + 0x188);
    sub_000000014066E3D0(pThis);
}

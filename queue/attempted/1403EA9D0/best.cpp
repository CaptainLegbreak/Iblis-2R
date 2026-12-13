void sub_00000001403AEE60(void* pA, void* pB);   // 0x00000001403AEE60
int sub_00000001402562D0(void* pB);   // 0x00000001402562D0
void sub_0000000140254410(void* pB, int nType, int nValue, int nFlags);   // 0x0000000140254410

// 0x00000001403EA9D0
void sub_00000001403EA9D0(void* pA, void* pB)
{
    sub_00000001403AEE60(pA, pB);
    sub_0000000140254410(pB, 10, sub_00000001402562D0(pB), 0);
}

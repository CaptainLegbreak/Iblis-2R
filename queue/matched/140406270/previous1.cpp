void sub_00000001403772D0(void* p1, int n2, int n3);   // 0x00000001403772D0

// 0x0000000140406270
void sub_0000000140406270(char* pThis, const int* pA, const int* pB)
{
    sub_00000001403772D0(*(void**)(pThis + 8), *pB, *pA);
}

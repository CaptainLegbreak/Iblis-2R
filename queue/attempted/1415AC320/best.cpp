void sub_00000001415428D0(void* p, void* q, int n);   // 0x00000001415428D0

// 0x00000001415AC320
void sub_00000001415AC320(void* pException, char* pFrame)
{
    sub_00000001415428D0(*(void**)(pFrame + 0x40), *(void**)(pFrame + 0x48), 1);
}

void sub_00000001414B4290(void* p, void* q, int n);   // 0x00000001414B4290

// 0x000000014151DC30
void sub_000000014151DC30(void* pException, char* pFrame)
{
    sub_00000001414B4290(*(void**)(pFrame + 0x40), *(void**)(pFrame + 0x48), 1);
}

void sub_000000014106DA50(void* a1, int a2, void* a3, void* a4);   // 0x000000014106DA50

// 0x0000000141070DB0
void sub_0000000141070DB0(char* p1, int* p2, void* p3)
{
    sub_000000014106DA50(*(void**)(p1 + 0x8), *p2, p3, p1 + 0x10);
}

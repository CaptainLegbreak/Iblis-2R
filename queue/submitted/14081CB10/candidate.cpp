void sub_000000014081F400(void* a1, void* a2, int a3);   // 0x000000014081F400

// 0x000000014081CB10
void sub_000000014081CB10(char* p1, void* p2)
{
    sub_000000014081F400(*(void**)(p1 + 0x8), p2, 0);
}

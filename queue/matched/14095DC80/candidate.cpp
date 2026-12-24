void sub_000000014095D4F0(void* a1, void* a2, void* a3);   // 0x000000014095D4F0

// 0x000000014095DC80
void sub_000000014095DC80(char* p1, void* p2, char* p3)
{
    sub_000000014095D4F0(p1 + 0x8, p2, *(void**)p3);
}

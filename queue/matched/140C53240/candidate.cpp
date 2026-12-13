void sub_0000000140C49E50(void* a1, void* a2, void* a3);   // 0x0000000140C49E50

// 0x0000000140C53240
void sub_0000000140C53240(char* p1, void* p2, char* p3)
{
    sub_0000000140C49E50(*(void**)(p1 + 0x8), p2, *(void**)p3);
}

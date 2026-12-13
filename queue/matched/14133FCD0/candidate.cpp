void sub_000000014113ACC0(void* a1, void* a2);   // 0x000000014113ACC0

// 0x000000014133FCD0
void sub_000000014133FCD0(char* p1)
{
    sub_000000014113ACC0(p1 + 0x10, *(void**)(p1 + 0x10));
}

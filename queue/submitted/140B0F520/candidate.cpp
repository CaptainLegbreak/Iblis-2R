void sub_0000000140B0F080(void* p1, void* p2, void* p3);   // 0x0000000140B0F080

// Forwards with the first argument moved to the end.
// 0x0000000140B0F520
void sub_0000000140B0F520(void* p1, void* p2, void* p3)
{
    sub_0000000140B0F080(p2, p3, p1);
}

bool sub_00000001410073F0(void* pThis, void* a, void* b, int nKind); // 0x00000001410073F0
struct Span_140FA0040;
void sub_0000000140FA0040(Span_140FA0040* pSpan);   // 0x0000000140FA0040

// 0x00000001410038A0
void sub_00000001410038A0(void* pThis, void* a, void* b)
{
    if (!sub_00000001410073F0(pThis, a, b, 0x1B))
        sub_0000000140FA0040((Span_140FA0040*)pThis);
}

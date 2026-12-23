bool sub_000000014108B6C0(void* pThis, void* a, void* b, int nKind); // 0x000000014108B6C0
struct Span_141024310;
void sub_0000000141024310(Span_141024310* pSpan);   // 0x0000000141024310

// 0x0000000141087B70
void sub_0000000141087B70(void* pThis, void* a, void* b)
{
    if (!sub_000000014108B6C0(pThis, a, b, 0x1B))
        sub_0000000141024310((Span_141024310*)pThis);
}

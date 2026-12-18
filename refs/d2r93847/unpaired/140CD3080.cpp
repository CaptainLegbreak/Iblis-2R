// Dear ImGui's InputInt2 shape: calls 0x140CD3750 (InputScalarN) with data type 4 (S32), 2 components, no step and
// the "%d" format.

void sub_0000000140CD3750(void* pFirst, int nKind, void* pSecond, int nMode, void* pExtra1, void* pExtra2, void* pThird, int nFourth);   // 0x0000000140CD3750

// 0x0000000140CD3080
void sub_0000000140CD3080(void* pLabel, void* pValues, int nFlags)
{
    sub_0000000140CD3750(pLabel, 4, pValues, 2, nullptr, nullptr, (void*)"%d", nFlags);
}

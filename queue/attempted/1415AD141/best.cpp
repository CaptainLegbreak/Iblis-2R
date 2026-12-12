struct D2FrameStrc { char pad0x00[0x48]; int* pValue; };
void sub_000000014159EBB0(int n);   // 0x000000014159EBB0

// 0x00000001415AD141
void sub_00000001415AD141(void* pUnused, D2FrameStrc* pFrame)
{
    sub_000000014159EBB0(*pFrame->pValue);
}

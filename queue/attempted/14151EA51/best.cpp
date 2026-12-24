struct D2FrameStrc { char pad0x00[0x48]; int* pValue; };
void sub_00000001415104F0(int n);   // 0x00000001415104F0

// 0x000000014151EA51
void sub_000000014151EA51(void* pUnused, D2FrameStrc* pFrame)
{
    sub_00000001415104F0(*pFrame->pValue);
}

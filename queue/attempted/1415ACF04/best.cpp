struct D2FrameStrc { char pad0x00[0x48]; int* pValue; };
void sub_000000014158D48C(int n);   // 0x000000014158D48C

// 0x00000001415ACF04
void sub_00000001415ACF04(void* pUnused, D2FrameStrc* pFrame)
{
    sub_000000014158D48C(*pFrame->pValue);
}

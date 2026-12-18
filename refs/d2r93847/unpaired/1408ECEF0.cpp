// Stores 0x14120D700's value at +0x8C of the loading state, then runs 0x140856C70 on it.

struct D2RLoadingStrc
{
    char _unk0x00[0x8C];
    int n0x8C;                                       // +0x8C
    char _unk0x90[0xD8];
    void* p0x168;                                    // +0x168
};

int sub_000000014120D700();   // 0x000000014120D700
void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

// 0x00000001408ECEF0
void sub_00000001408ECEF0(D2RLoadingStrc* pLoading)
{
    pLoading->n0x8C = sub_000000014120D700();
    sub_0000000140856C70(pLoading);
}

// Stores 0x14122C2C0's value at +0x168 of the loading state, then runs 0x140856C70 on it.

struct D2RLoadingStrc
{
    char _unk0x00[0x168];
    void* p0x168;                                    // +0x168
};

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0
void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

// 0x0000000140865DC0
void sub_0000000140865DC0(D2RLoadingStrc* pLoading)
{
    pLoading->p0x168 = (void*)sub_000000014122C2C0();
    sub_0000000140856C70(pLoading);
}

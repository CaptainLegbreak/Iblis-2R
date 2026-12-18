// Stores 0x14122C2C0's value (after 0x14013C8B0 on 0x14013CE90's object) at +0x168, then runs 0x140856C70 on the
// object. Written from the disassembly.

struct D2RLoadingStrc
{
    char _unk0x000[0x168];
    void* p0x168;                      // +0x168
};

void* sub_000000014013CE90();   // 0x000000014013CE90
void sub_000000014013C8B0(void* pObject);   // 0x000000014013C8B0
unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0
void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

// 0x00000001408A8810
void sub_00000001408A8810(D2RLoadingStrc* pLoading)
{
    sub_000000014013C8B0(sub_000000014013CE90());
    pLoading->p0x168 = reinterpret_cast<void*>(sub_000000014122C2C0());
    sub_0000000140856C70(pLoading);
}

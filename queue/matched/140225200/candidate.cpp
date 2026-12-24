extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Unk140225200
{
    struct Head { void* a; void* b; void* c; void* d; Head() : a(nullptr), b(nullptr), c(nullptr) { memset(&d, 0, sizeof(d)); } } tHead;   // 0x00
    __int64 n20;                            // 0x20
    int n28;                                // 0x28

    Unk140225200();
};

// 0x0000000140225200
Unk140225200::Unk140225200()
    : tHead(), n20(100), n28(-1)
{
}

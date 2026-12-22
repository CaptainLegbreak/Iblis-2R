struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140C9FBA0(void* pUnused, int nValue);   // 0x0000000140C9FBA0
void __cdecl sub_00000001415D45B0();   // 0x00000001415D45B0
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

struct D2Interface1415D45B0Strc;
extern D2Interface1415D45B0Strc* g_0000000141E5AD80;   // 0x0000000141E5AD80
extern void* g_0000000141E5AD88;   // 0x0000000141E5AD88
extern void* g_0000000141E5AD90;   // 0x0000000141E5AD90

// 0x00000001400537F0
void sub_00000001400537F0()
{
    g_0000000141E5AD80 = reinterpret_cast<D2Interface1415D45B0Strc*>(sub_0000000140BB4BD0());
    g_0000000141E5AD88 = nullptr;
    g_0000000141E5AD90 = nullptr;
    sub_0000000140C9FBA0(nullptr, 0);
    atexit(sub_00000001415D45B0);
}

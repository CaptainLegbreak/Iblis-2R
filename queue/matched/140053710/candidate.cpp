struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140C24090(void* pUnused, int nValue);   // 0x0000000140C24090
void __cdecl sub_0000000141545DC0();   // 0x0000000141545DC0
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

struct D2Interface1415D45B0Strc;
extern D2Interface1415D45B0Strc* g_0000000141D6B9B0;   // 0x0000000141D6B9B0
extern void* g_0000000141D6B9B8;   // 0x0000000141D6B9B8
extern void* g_0000000141D6B9C0;   // 0x0000000141D6B9C0

// 0x0000000140053710
void sub_0000000140053710()
{
    g_0000000141D6B9B0 = reinterpret_cast<D2Interface1415D45B0Strc*>(sub_0000000140B3AC60());
    g_0000000141D6B9B8 = nullptr;
    g_0000000141D6B9C0 = nullptr;
    sub_0000000140C24090(nullptr, 0);
    atexit(sub_0000000141545DC0);
}

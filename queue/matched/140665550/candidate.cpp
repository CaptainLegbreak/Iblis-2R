struct sub_0000000140665550_Allocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014173E1F8[];   // 0x000000014173E1F8
extern void* g_0000000141EF6960;   // 0x0000000141EF6960

void EnumType_000000014014D5A0(void* pThis, const char* szName, void* p3, void* p4);   // 0x00000001406655A0

// 0x0000000140665550
void sub_0000000140665550()
{
    sub_0000000140665550_Allocator* pAllocator = reinterpret_cast<sub_0000000140665550_Allocator*>((char*)&g_0000000141A87F18);
    void* pType = pAllocator->Allocate(0x28, 8);
    EnumType_000000014014D5A0(pType, "__FieldType__", nullptr, nullptr);
    g_0000000141EF6960 = pType;
    *reinterpret_cast<const void**>(pType) = g_000000014173E1F8;
}

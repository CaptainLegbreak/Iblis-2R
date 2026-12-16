typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280

// Small string with a 16-byte inline buffer; the top bit of nCapacity marks inline storage.
struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18

    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140A691E0();   // 0x0000000140A691E0

// 0x0000000140A69260
void sub_0000000140A69260()
{
    ProtoString_1413B9650* pString = static_cast<ProtoString_1413B9650*>(GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10));
    if (pString)
        new (pString) ProtoString_1413B9650();
    g_0000000141DEAF58 = pString;
    sub_0000000140A6C280(sub_0000000140A691E0);
}

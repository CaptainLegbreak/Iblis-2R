struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern void* g_0000000141DEAF98;   // 0x0000000141DEAF98

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void* sub_0000000140A7F110(void* pMemory);   // 0x0000000140A7F110
void sub_0000000140A7F1C0();   // 0x0000000140A7F1C0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280

// 0x0000000140A7F280
void sub_0000000140A7F280()
{
    void* pMemory = GetAllocator()->Alloc(0xC8, 0x10);
    if (pMemory)
        pMemory = sub_0000000140A7F110(pMemory);
    g_0000000141DEAF98 = pMemory;
    sub_0000000140A6C280(sub_0000000140A7F1C0);
}

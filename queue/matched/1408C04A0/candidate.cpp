struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Buffers_14078ED00
{
    ~Buffers_14078ED00();   // 0x000000014078ED00
};

// 0x00000001408C04A0
void sub_00000001408C04A0(char** ppObject)
{
	char* pObject = *ppObject;
	if (pObject)
	{
		((Buffers_14078ED00*)(pObject + 8))->~Buffers_14078ED00();
		GetAllocator()->Free(pObject);
	}
}

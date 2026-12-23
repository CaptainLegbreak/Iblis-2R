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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Buffers_1407FFE20
{
    ~Buffers_1407FFE20();   // 0x00000001407FFE20
};

// 0x0000000140931D10
void sub_0000000140931D10(char** ppObject)
{
	char* pObject = *ppObject;
	if (pObject)
	{
		((Buffers_1407FFE20*)(pObject + 8))->~Buffers_1407FFE20();
		GetAllocator()->Free(pObject);
	}
}

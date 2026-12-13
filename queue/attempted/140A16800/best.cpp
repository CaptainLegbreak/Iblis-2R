class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* const g_00000001417320E0[];   // 0x00000001417320E0

struct Buffer_140A16800
{
    void* const* pVtbl;             // 0x00
    char pad_0008[0x20];            // 0x08
    void* pData;                    // 0x28
    char pad_0030[0x8];             // 0x30
    long long nCapacity;            // 0x38
};

// 0x0000000140A16800
void sub_0000000140A16800(Buffer_140A16800* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pBuffer->pData = nullptr;
    }
    pBuffer->pVtbl = g_00000001417320E0;
}

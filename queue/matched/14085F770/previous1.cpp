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

struct Owner_14085F770
{
    char pad_0000[0x168];           // 0x000
    void* pData;                    // 0x168
    char pad_0170[0x8];             // 0x170
    long long nCapacity;            // 0x178
};

void sub_000000014085FC90(Owner_14085F770* pOwner);   // 0x000000014085FC90

// 0x000000014085F770
void sub_000000014085F770(Owner_14085F770* pOwner)
{
    if (pOwner->nCapacity >= 0)
    {
        void* pData = pOwner->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pOwner->pData = nullptr;
    }
    sub_000000014085FC90(pOwner);
}

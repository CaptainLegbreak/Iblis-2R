class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_85FC90
{
    char pad_0000[0x168];           // 0x000
    void* pData;                    // 0x168
    char pad_0170[0x8];             // 0x170
    long long nCapacity;            // 0x178
};

void sub_00000001407EEA40(Object_85FC90*p);   // 0x00000001407EEA40

// 0x00000001407EE520
void sub_00000001407EE520(Object_85FC90* pOwner)
{
    if (pOwner->nCapacity >= 0)
    {
        void* pData = pOwner->pData;
        sub_0000000140B3AC60()->Free(pData);
        pOwner->pData = nullptr;
    }
    sub_00000001407EEA40(pOwner);
}

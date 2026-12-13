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

struct Buffer_140518770
{
    void* pData;                    // 0x000
    char pad_0008[0x8];             // 0x008
    long long nCapacity;            // 0x010
    char pad_0018[0x200];           // 0x018
    bool bOwned;                    // 0x218
};

// 0x0000000140518770
void sub_0000000140518770(Buffer_140518770* pBuffer)
{
    if (pBuffer->bOwned && pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pBuffer->pData = nullptr;
    }
    pBuffer->bOwned = false;
}

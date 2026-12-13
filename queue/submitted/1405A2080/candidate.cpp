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

void sub_000000014091C340(void* pObject);   // 0x000000014091C340
// iblis: differs the object pointer is passed in rcx here; other units declare it without the parameter
void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

struct Owner_1405A2080
{
    char pad_0000[0x110];           // 0x000
    void* pData;                    // 0x110
    char pad_0118[0x8];             // 0x118
    long long nCapacity;            // 0x120
    char pad_0128[0xA0];            // 0x128
    void* p1C8;                     // 0x1C8
    char pad_01D0[0x10];            // 0x1D0
    void* p1E0;                     // 0x1E0
};

// 0x00000001405A2080
void sub_00000001405A2080(Owner_1405A2080* pOwner)
{
    if (pOwner->p1E0)
    {
        sub_000000014091C340(pOwner->p1E0);
    }
    if (pOwner->p1C8)
    {
        sub_000000014084CCB0(pOwner->p1C8);
    }
    if (pOwner->nCapacity >= 0)
    {
        void* pData = pOwner->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

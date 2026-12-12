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

typedef void (*sub_00000001407956E0_Free)(void* pMemory);
extern sub_00000001407956E0_Free g_0000000141EF86A0;   // 0x0000000141EF86A0

struct sub_00000001407956E0_Buffer
{
    char aInline[0xC00];
    void* pData;                            // 0xC00
};

// 0x00000001407956E0
void sub_00000001407956E0(sub_00000001407956E0_Buffer* pThis)
{
    void* pData = pThis->pData;
    if (pData != pThis)
    {
        if (g_0000000141EF86A0)
            g_0000000141EF86A0(pData);
        else
            sub_0000000140BB4BD0()->Free(pData);
    }
}

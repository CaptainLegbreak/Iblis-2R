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

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

struct sub_0000000140727780_Buffer
{
    char aInline[0xC00];
    void* pData;                            // 0xC00
};

// 0x0000000140727780
void sub_0000000140727780(sub_0000000140727780_Buffer* pThis)
{
    void* pData = pThis->pData;
    if (pData != pThis)
    {
        if (g_0000000141E09438)
            g_0000000141E09438(pData);
        else
            sub_0000000140B3AC60()->Free(pData);
    }
}

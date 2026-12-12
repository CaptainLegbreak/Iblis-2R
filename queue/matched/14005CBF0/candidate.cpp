struct sub_000000014005CBF0_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Release(void* pHandle) = 0;  // 0x20
};

struct sub_000000014005CBF0_Handle
{
    void* pHandle;                          // 0x00
    void* pUnk08;                           // 0x08
    long long nId;                          // 0x10
};

// 0x0000000140BB4BD0
sub_000000014005CBF0_Service* sub_0000000140BB4BD0();

// 0x000000014005CBF0
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis)
{
    if (pThis->nId >= 0)
    {
        void* pHandle = pThis->pHandle;
        sub_0000000140BB4BD0()->Release(pHandle);
    }
}

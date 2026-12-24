struct IProvider
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Get();
};

bool sub_0000000140796530(void* pTarget, void* pFirst, void* pSecond, unsigned char nFlag, void* pBuffer);   // 0x0000000140796530

// 0x00000001407964F0
bool sub_00000001407964F0(IProvider* pProvider, void* pFirst, void* pSecond, unsigned char nFlag, void* pBuffer)
{
    return sub_0000000140796530(pProvider->Get(), pFirst, pSecond, nFlag, pBuffer);
}

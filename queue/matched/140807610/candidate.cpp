struct IProvider
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Get();
};

bool sub_0000000140807650(void* pTarget, void* pFirst, void* pSecond, unsigned char nFlag, void* pBuffer);   // 0x0000000140807650

// 0x0000000140807610
bool sub_0000000140807610(IProvider* pProvider, void* pFirst, void* pSecond, unsigned char nFlag, void* pBuffer)
{
    return sub_0000000140807650(pProvider->Get(), pFirst, pSecond, nFlag, pBuffer);
}

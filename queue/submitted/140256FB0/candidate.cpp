struct sub_0000000140256FB0_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Release(void* pHandle) = 0;  // 0x20
};

struct sub_0000000140256FB0_Element
{
    void* pUnk00;                           // 0x00
    void* pData;                            // 0x08
    void* pUnk10;                           // 0x10
    long long nCapacity;                    // 0x18
    char aUnknown20[0xA0 - 0x20];
};

// 0x0000000140BB4BD0
sub_0000000140256FB0_Service* sub_0000000140BB4BD0();

// 0x0000000140256FB0
void sub_0000000140256FB0(sub_0000000140256FB0_Element* pFirst, sub_0000000140256FB0_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140BB4BD0()->Release(pData);
            pFirst->pData = nullptr;
        }
    }
}

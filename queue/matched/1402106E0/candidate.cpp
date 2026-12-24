struct sub_00000001402106E0_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Release(void* pHandle) = 0;  // 0x20
};

struct sub_00000001402106E0_Element
{
    void* pUnk00;                           // 0x00
    void* pData;                            // 0x08
    void* pUnk10;                           // 0x10
    long long nCapacity;                    // 0x18
    char aUnknown20[0xA0 - 0x20];
};

// 0x0000000140B3AC60
sub_00000001402106E0_Service* sub_0000000140B3AC60();

// 0x00000001402106E0
void sub_00000001402106E0(sub_00000001402106E0_Element* pFirst, sub_00000001402106E0_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140B3AC60()->Release(pData);
            pFirst->pData = nullptr;
        }
    }
}

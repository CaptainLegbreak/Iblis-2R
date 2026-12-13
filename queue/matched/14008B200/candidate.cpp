struct sub_000000014008B200_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Release(void* pHandle) = 0;  // 0x20
};

struct sub_000000014008B200_Element
{
    void* pData;                            // 0x00
    void* pUnk08;                           // 0x08
    long long nCapacity;                    // 0x10
    char aUnknown18[0x818 - 0x18];
};

// 0x0000000140BB4BD0
sub_000000014008B200_Service* sub_0000000140BB4BD0();

// 0x000000014008B200
void sub_000000014008B200(sub_000000014008B200_Element* pFirst, sub_000000014008B200_Element* pLast)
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

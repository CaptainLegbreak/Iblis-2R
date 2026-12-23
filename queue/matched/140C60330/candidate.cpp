typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
struct Record_1406AE850;
Record_1406AE850* sub_0000000140C04D00(Record_1406AE850* pThis, const Record_1406AE850* pOther);   // 0x0000000140C04D00

struct Element_0000000140C60330
{
    Payload_140C2D9A0 tPayload;     // +0x000
    char pad10[0x18];               // +0x010
    unsigned long long nValue;      // +0x028
    char aBlock[0x120];             // +0x030, copied by sub_0000000140C04D00
    unsigned long long nTrailer;    // +0x150
};

// 0x0000000140C60330
Element_0000000140C60330* sub_0000000140C60330(const Element_0000000140C60330* pFirst, const Element_0000000140C60330* pLast, Element_0000000140C60330* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (&pDest->tPayload) Payload_140C2D9A0(pFirst->tPayload);
        pDest->nValue = pFirst->nValue;
        sub_0000000140C04D00((Record_1406AE850*)pDest->aBlock, (const Record_1406AE850*)pFirst->aBlock);
        pDest->nTrailer = pFirst->nTrailer;
    }
    return pDest;
}

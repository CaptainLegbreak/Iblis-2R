typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};
struct Record_14063F090;
Record_14063F090* sub_0000000140B8A690(Record_14063F090* pThis, const Record_14063F090* pOther);   // 0x0000000140B8A690

struct Element_0000000140BE4F20
{
    Payload_140BB2AB0 tPayload;     // +0x000
    char pad10[0x18];               // +0x010
    unsigned long long nValue;      // +0x028
    char aBlock[0x100];             // +0x030, copied by sub_0000000140B8A690
    unsigned long long nTrailer;    // +0x150
};

// 0x0000000140BE4F20
Element_0000000140BE4F20* sub_0000000140BE4F20(const Element_0000000140BE4F20* pFirst, const Element_0000000140BE4F20* pLast, Element_0000000140BE4F20* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (&pDest->tPayload) Payload_140BB2AB0(pFirst->tPayload);
        pDest->nValue = pFirst->nValue;
        sub_0000000140B8A690((Record_14063F090*)pDest->aBlock, (const Record_14063F090*)pFirst->aBlock);
        pDest->nTrailer = pFirst->nTrailer;
    }
    return pDest;
}

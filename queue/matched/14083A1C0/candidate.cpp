typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Payload_1402A5F00
{
    char data[0xB8];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050
};

struct Element_140834E10;
void sub_0000000140834E10(Element_140834E10* pFirst, Element_140834E10* pLast);   // 0x0000000140834E10

struct Item_14083A1C0
{
    int nKey;                       // 0x00
    int nPad;                       // 0x04
    Payload_1402A5F00 tPayload;     // 0x08

    Item_14083A1C0(const Item_14083A1C0& other) : nKey(other.nKey), tPayload(other.tPayload) {}
};

struct Backout_14083A1C0
{
    Item_14083A1C0* pFirst;
    Item_14083A1C0* pLast;

    Backout_14083A1C0(Item_14083A1C0* pDest) : pFirst(pDest), pLast(pDest) {}
    ~Backout_14083A1C0() { sub_0000000140834E10((Element_140834E10*)pFirst, (Element_140834E10*)pLast); }

    void EmplaceBack(const Item_14083A1C0& tValue)
    {
        new (pLast) Item_14083A1C0(tValue);
        ++pLast;
    }

    Item_14083A1C0* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Copy-constructs [pFirst, pLast) into the raw storage at pDest behind a construction guard and returns the end of
// the copies.
// 0x000000014083A1C0
Item_14083A1C0* sub_000000014083A1C0(void* pAllocator, Item_14083A1C0* pFirst, Item_14083A1C0* pLast, Item_14083A1C0* pDest)
{
    Item_14083A1C0* pOut = pDest;
    for (Item_14083A1C0* p = pFirst; p != pLast; ++pOut, ++p)
    {
        pOut->nKey = p->nKey;
        // The source payload is addressed from the destination plus the fixed source-to-destination distance,
        // which is how the original forms it.
        new (&pOut->tPayload) Payload_1402A5F00(*(Payload_1402A5F00*)((char*)&pOut->tPayload + ((char*)p - (char*)pOut)));
    }
    sub_0000000140834E10((Element_140834E10*)pOut, (Element_140834E10*)pOut);
    return pOut;
}

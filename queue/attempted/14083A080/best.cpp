// Copy-constructs the elements of [pFirst, pLast) into the raw storage at pDest (0xC8-byte elements whose first member is a 0xB8-byte payload).

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct Element_14083A080
{
    Payload_1402A5F60 tPayload;             // 0x00
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    int nC0;                                // 0xC0
    unsigned char nC4;                      // 0xC4
    unsigned char nC5;                      // 0xC5
    unsigned char nC6;                      // 0xC6
};

struct Backout_14083A080
{
    Element_14083A080* pFirst;
    Element_14083A080* pLast;

    void EmplaceBack(const Element_14083A080& tValue)
    {
        new (pLast) Element_14083A080(tValue);
        ++pLast;
    }
};

// 0x000000014083A080
void sub_000000014083A080(void* pOwner, const Element_14083A080* pFirst, const Element_14083A080* pLast, Element_14083A080* pDest)
{
    Backout_14083A080 tBackout = { pDest, pDest };
    for (; pFirst != pLast; ++pFirst)
        tBackout.EmplaceBack(*pFirst);
}

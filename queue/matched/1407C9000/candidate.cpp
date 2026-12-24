#include <new>

typedef unsigned long long size_t;

struct Payload_14025E1B0
{
    char data[0xB8];

    Payload_14025E1B0(const Payload_14025E1B0& other);   // 0x000000014025D300
};

struct Element_1407C3CD0;
void sub_00000001407C3CD0(Element_1407C3CD0* pFirst, Element_1407C3CD0* pLast);   // 0x00000001407C3CD0

struct Item_1407C9000
{
    int nKey;                       // 0x00
    int nPad;                       // 0x04
    Payload_14025E1B0 tPayload;     // 0x08

    Item_1407C9000(const Item_1407C9000& other) : nKey(other.nKey), tPayload(other.tPayload) {}
};

struct Backout_1407C9000
{
    Item_1407C9000* pFirst;
    Item_1407C9000* pLast;

    Backout_1407C9000(Item_1407C9000* pDest) : pFirst(pDest), pLast(pDest) {}
    ~Backout_1407C9000() { sub_00000001407C3CD0((Element_1407C3CD0*)pFirst, (Element_1407C3CD0*)pLast); }

    void EmplaceBack(const Item_1407C9000& tValue)
    {
        new (pLast) Item_1407C9000(tValue);
        ++pLast;
    }

    Item_1407C9000* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Copy-constructs [pFirst, pLast) into the raw storage at pDest behind a construction guard and returns the end of
// the copies.
// 0x00000001407C9000
Item_1407C9000* sub_00000001407C9000(void* pAllocator, Item_1407C9000* pFirst, Item_1407C9000* pLast, Item_1407C9000* pDest)
{
    Item_1407C9000* pOut = pDest;
    for (Item_1407C9000* p = pFirst; p != pLast; ++pOut, ++p)
    {
        pOut->nKey = p->nKey;
        // The source payload is addressed from the destination plus the fixed source-to-destination distance,
        // which is how the original forms it.
        new (&pOut->tPayload) Payload_14025E1B0(*(Payload_14025E1B0*)((char*)&pOut->tPayload + ((char*)p - (char*)pOut)));
    }
    sub_00000001407C3CD0((Element_1407C3CD0*)pOut, (Element_1407C3CD0*)pOut);
    return pOut;
}

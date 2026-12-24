// Copy-constructs the object: copies the first 24 bytes, then builds the container at +0x18 empty and copies the
// source's into it.
struct Array_140AB6310
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
};

struct Pair_140AB63A0
{
    unsigned long long a[2];
};

struct Object_140AB63A0
{
    Pair_140AB63A0 tHead;        // 0x00
    void* p10;                   // 0x10
    Array_140AB6310 tItems;  // 0x18
};

void sub_0000000140AB6310(Array_140AB6310* pArray, unsigned int nMinCapacity);   // 0x0000000140AB6310
Array_140AB6310* sub_0000000140AB6630(Array_140AB6310* pItems, Array_140AB6310* pFrom);   // 0x0000000140AB6630

// 0x0000000140AB63A0
Object_140AB63A0* sub_0000000140AB63A0(Object_140AB63A0* pThis, const Object_140AB63A0* pFrom)
{
    pThis->tHead = pFrom->tHead;
    pThis->p10 = pFrom->p10;
    pThis->tItems.p0 = pFrom->tItems.p0;
    pThis->tItems.p8 = 0;
    pThis->tItems.p10 = 0;
    sub_0000000140AB6310(&pThis->tItems, 0);
    sub_0000000140AB6630(&pThis->tItems, (Array_140AB6310*)&pFrom->tItems);
    return pThis;
}

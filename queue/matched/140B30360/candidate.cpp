// Copy-constructs the object: copies the first 24 bytes, then builds the container at +0x18 empty and copies the
// source's into it.
struct Array_140B302D0
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
};

struct Pair_140B30360
{
    unsigned long long a[2];
};

struct Object_140B30360
{
    Pair_140B30360 tHead;        // 0x00
    void* p10;                   // 0x10
    Array_140B302D0 tItems;  // 0x18
};

void sub_0000000140B302D0(Array_140B302D0* pArray, unsigned int nMinCapacity);   // 0x0000000140B302D0
Array_140B302D0* sub_0000000140B305F0(Array_140B302D0* pItems, Array_140B302D0* pFrom);   // 0x0000000140B305F0

// 0x0000000140B30360
Object_140B30360* sub_0000000140B30360(Object_140B30360* pThis, const Object_140B30360* pFrom)
{
    pThis->tHead = pFrom->tHead;
    pThis->p10 = pFrom->p10;
    pThis->tItems.p0 = pFrom->tItems.p0;
    pThis->tItems.p8 = 0;
    pThis->tItems.p10 = 0;
    sub_0000000140B302D0(&pThis->tItems, 0);
    sub_0000000140B305F0(&pThis->tItems, (Array_140B302D0*)&pFrom->tItems);
    return pThis;
}

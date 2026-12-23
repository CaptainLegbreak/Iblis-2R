// Destroys the array's elements, wherever they live (inline after the header, or on the heap when the top bit is set), then frees the array.
struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pSlots, int nFirst, int nLast);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the verified callers 0x1407FD010 and 0x1415BA540 pass the same array type to it

struct OwnedArray_140F5D490
{
    Array_00000001407FD010 tArray;

    void* Data()
    {
        return (int)tArray.nHeader < 0 ? tArray.pHeap : (void*)(((unsigned long long)&tArray.pHeap + 7) & ~7ull);
    }

    ~OwnedArray_140F5D490()
    {
        if (Data())
        {
            unsigned int nCount = tArray.nHeader & 0x7FFFFFFF;
            sub_00000001407EE620((Slot_1407EE620*)(Data()), 0, nCount);
        }
        sub_00000001407ECC80(&tArray);
    }
};

struct Entry_140F5D490
{
    void* pKey;                             // 0x00
    OwnedArray_140F5D490 tValues;           // 0x08
    char unk0x18[0x40];
};

// Destroys nCount 0x58-byte entries starting at pData, each one's inline-or-heap array.
// 0x0000000140F5D490
void sub_0000000140F5D490(Entry_140F5D490* pData, void* pUnused, unsigned int nCount)
{
    Entry_140F5D490* pEnd = pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        pEnd[i].~Entry_140F5D490();
}

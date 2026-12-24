// Destroys the array's elements, wherever they live (inline after the header, or on the heap when the top bit is set), then frees the array.
struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pSlots, int nFirst, int nLast);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the verified callers 0x14078BEF0 and 0x14152BDA0 pass the same array type to it

struct OwnedArray_140ED9160
{
    Array_000000014078BEF0 tArray;

    void* Data()
    {
        return (int)tArray.nHeader < 0 ? tArray.pHeap : (void*)(((unsigned long long)&tArray.pHeap + 7) & ~7ull);
    }

    ~OwnedArray_140ED9160()
    {
        if (Data())
        {
            unsigned int nCount = tArray.nHeader & 0x7FFFFFFF;
            sub_000000014077D500((Slot_14077D500*)(Data()), 0, nCount);
        }
        sub_000000014077BB60(&tArray);
    }
};

struct Entry_140ED9160
{
    void* pKey;                             // 0x00
    OwnedArray_140ED9160 tValues;           // 0x08
    char unk0x18[0x40];
};

// Destroys nCount 0x58-byte entries starting at pData, each one's inline-or-heap array.
// 0x0000000140ED9160
void sub_0000000140ED9160(Entry_140ED9160* pData, void* pUnused, unsigned int nCount)
{
    Entry_140ED9160* pEnd = pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        pEnd[i].~Entry_140ED9160();
}

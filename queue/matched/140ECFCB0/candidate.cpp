// Destructor of an object holding two inline-or-heap arrays (at +0x40 and +0x90): each one's elements are destroyed,
// then its storage freed, in reverse order of the members.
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
void sub_000000014077D500(Slot_14077D500* pData, int nFirst, int nCount);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the verified callers 0x14078BEF0 and 0x14152BDA0 pass the same array type to it

struct OwnedArray_140ECFCB0
{
    Array_000000014078BEF0 tArray;

    void* Data()
    {
        return (int)tArray.nHeader < 0 ? tArray.pHeap : (void*)(((unsigned long long)&tArray.pHeap + 7) & ~7ull);
    }

    ~OwnedArray_140ECFCB0()
    {
        if (Data())
        {
            unsigned int nCount = tArray.nHeader & 0x7FFFFFFF;
            sub_000000014077D500((Slot_14077D500*)Data(), 0, nCount);
        }
        sub_000000014077BB60(&tArray);
    }
};

struct Object_140ECFCB0
{
    char unk0x00[0x40];
    OwnedArray_140ECFCB0 tFirst;            // 0x40
    char unk0x50[0x40];
    OwnedArray_140ECFCB0 tSecond;           // 0x90

    ~Object_140ECFCB0();
};

// 0x0000000140ECFCB0
Object_140ECFCB0::~Object_140ECFCB0()
{
}

// Destructor of an object holding two inline-or-heap arrays (at +0x40 and +0x90): each one's elements are destroyed,
// then its storage freed, in reverse order of the members.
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
void sub_00000001407EE620(Slot_1407EE620* pData, int nFirst, int nCount);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the verified callers 0x1407FD010 and 0x1415BA540 pass the same array type to it

struct OwnedArray_140F53FE0
{
    Array_00000001407FD010 tArray;

    void* Data()
    {
        return (int)tArray.nHeader < 0 ? tArray.pHeap : (void*)(((unsigned long long)&tArray.pHeap + 7) & ~7ull);
    }

    ~OwnedArray_140F53FE0()
    {
        if (Data())
        {
            unsigned int nCount = tArray.nHeader & 0x7FFFFFFF;
            sub_00000001407EE620((Slot_1407EE620*)Data(), 0, nCount);
        }
        sub_00000001407ECC80(&tArray);
    }
};

struct Object_140F53FE0
{
    char unk0x00[0x40];
    OwnedArray_140F53FE0 tFirst;            // 0x40
    char unk0x50[0x40];
    OwnedArray_140F53FE0 tSecond;           // 0x90

    ~Object_140F53FE0();
};

// 0x0000000140F53FE0
Object_140F53FE0::~Object_140F53FE0()
{
}

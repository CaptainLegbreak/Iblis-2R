// Destructor of an object with two element arrays (+0x68, 0x50 bytes each, 0x1407FD010), an inline-or-heap array
// (+0x108) and a heap block of 0x58-byte entries (+0x158, count +0x160), destroyed in reverse member order.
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

struct OwnedArray_140F5CDC0
{
    Array_00000001407FD010 tArray;

    void* Data()
    {
        return (int)tArray.nHeader < 0 ? tArray.pHeap : (void*)(((unsigned long long)&tArray.pHeap + 7) & ~7ull);
    }

    ~OwnedArray_140F5CDC0()
    {
        if (Data())
        {
            unsigned int nCount = tArray.nHeader & 0x7FFFFFFF;
            sub_00000001407EE620((Slot_1407EE620*)Data(), 0, nCount);
        }
        sub_00000001407ECC80(&tArray);
    }
};

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

void sub_00000001407FD010(Array_00000001407FD010* pThis);   // 0x00000001407FD010

struct Element_140F5CDC0
{
    Array_00000001407FD010 tArray;
    char unk0x10[0x40];

    ~Element_140F5CDC0() { sub_00000001407FD010(&tArray); }
};

struct Entry_140F5D490;
void sub_0000000140F5D490(Entry_140F5D490* pData, void* pUnused, unsigned int nCount);   // 0x0000000140F5D490

struct EntryBlock_140F5CDC0
{
    Entry_140F5D490* pData;                 // 0x00
    unsigned int nCount;                    // 0x08

    ~EntryBlock_140F5CDC0()
    {
        if (pData)
        {
            sub_0000000140F5D490(pData, nullptr, nCount);
            if (pData)
            {
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pData, 0);
                else
                    sub_00000001407E3030(pData, 0);
                pData = nullptr;
            }
        }
    }
};

struct Object_140F5CDC0
{
    char unk0x00[0x68];
    Element_140F5CDC0 aElements[2];         // 0x68
    OwnedArray_140F5CDC0 tArray;            // 0x108
    char unk0x118[0x40];
    EntryBlock_140F5CDC0 tEntries;          // 0x158

    ~Object_140F5CDC0();
};

// 0x0000000140F5CDC0
Object_140F5CDC0::~Object_140F5CDC0()
{
}

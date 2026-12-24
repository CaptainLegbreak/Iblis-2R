// Destructor: destroys the 0xE0-byte entries of the array at +0x58 through 0x140078610 and frees both owned arrays
// (+0x58 and +0x18).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140078610
{
    char aData[0xD0];
};

void sub_0000000140078610(Entry_140078610* pFirst, Entry_140078610* pLast);   // 0x0000000140078610

struct EntryArray_140078550
{
    Entry_140078610* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~EntryArray_140078550()
    {
        sub_0000000140078610(pData, pData + nCount);
        if (!bNotOwned)
        {
            Entry_140078610* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct RawArray_140078550
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~RawArray_140078550()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Object_140078550
{
    char aUnk00[0x20];
    RawArray_140078550 tRaw;                    // 0x20
    char aUnk30[0x60 - 0x38];
    EntryArray_140078550 tEntries;              // 0x60
    __declspec(noinline) ~Object_140078550();
};

// 0x0000000140078550
Object_140078550::~Object_140078550()
{
}

#include <emmintrin.h>
// Non-original whole-row extent and composed value boundary, proved by334990 and row stride790.
struct Value
{
    char bytes[0x700];
    Value& operator=(const Value&);   // 0x00000001402EB3E0
};
struct Header{int a,b,c,d;};struct Row{Header header;Value value;Row& operator=(const Row& other){header=other.header;value=other.value;return *this;}~Row(){((Object_140078550*)&value)->~Object_140078550();}};struct Array{Row* data;unsigned long long count;};
// 0x00000001402EED40
Row* sub_00000001402EED40(Array* array,Row* first){auto destination=first;auto last=array->data+array->count;for(auto source=first+1;source!=last;++destination,++source)*destination=*source;auto end=array->data+array->count;for(auto at=destination;at!=end;++at)at->~Row();--array->count;return first;}

// Destructor: destroys the 0xE0-byte entries of the array at +0x58 through 0x140087440 and frees both owned arrays
// (+0x58 and +0x18).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_140087440
{
    char aData[0xe0];
};

void sub_0000000140087440(Entry_140087440* pFirst, Entry_140087440* pLast);   // 0x0000000140087440

struct EntryArray_140087380
{
    Entry_140087440* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~EntryArray_140087380()
    {
        sub_0000000140087440(pData, pData + nCount);
        if (!bNotOwned)
        {
            Entry_140087440* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct RawArray_140087380
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~RawArray_140087380()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Object_140087380
{
    char aUnk00[0x18];
    RawArray_140087380 tRaw;                    // 0x18
    char aUnk30[0x58 - 0x30];
    EntryArray_140087380 tEntries;              // 0x58
    __declspec(noinline) ~Object_140087380();
};

// 0x0000000140087380
Object_140087380::~Object_140087380()
{
}

#include <emmintrin.h>
// Non-original whole-row extent and composed value boundary, proved by334990 and row stride790.
struct Value
{
    char bytes[0x780];
    Value& operator=(const Value&);   // 0x0000000140334990
};
struct Header{int a,b,c,d;};struct Row{Header header;Value value;Row& operator=(const Row& other){header=other.header;value=other.value;return *this;}~Row(){((Object_140087380*)&value)->~Object_140087380();}};struct Array{Row* data;unsigned long long count;};
// 0x00000001403392D0
Row* sub_00000001403392D0(Array* array,Row* first){auto destination=first;auto last=array->data+array->count;for(auto source=first+1;source!=last;++destination,++source)*destination=*source;auto end=array->data+array->count;for(auto at=destination;at!=end;++at)at->~Row();--array->count;return first;}

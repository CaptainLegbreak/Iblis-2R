extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

  // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
  __declspec(noalias)   Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (!bLocal)
        {
            void* pMemory = *(void* volatile*)&pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    Inner_14051EDB0& operator=(Inner_14051EDB0&& tOther)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tOther));
        return *this;
    }
};


// Eight bytes copied as one block.
struct Pair_14059C0A0
{
    int nFirst;
    int nSecond;
    int nThird;

    Pair_14059C0A0(const Pair_14059C0A0& o) { memcpy(this, &o, sizeof(*this)); }
    Pair_14059C0A0& operator=(const Pair_14059C0A0& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

// A 0x68-byte entry: a name and three values.
#pragma pack(push, 4)
struct Entry_14059C0A0
{
    Inner_14051EDB0 tName;              // 0x00
    int n58;                            // 0x58
    Pair_14059C0A0 t5C;                 // 0x5C

    Entry_14059C0A0(Entry_14059C0A0&& tOther) = default;
    Entry_14059C0A0& operator=(Entry_14059C0A0&& tOther) = default;
};
#pragma pack(pop)

struct Table_14059C0A0
{
    char a00[0x38];
    Entry_14059C0A0* pEntries;          // 0x38
};

// Swaps two entries of the table.
// 0x000000014059C0A0
void sub_000000014059C0A0(Table_14059C0A0* pTable, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14059C0A0& tFirst = pTable->pEntries[nFirst];
    Entry_14059C0A0& tSecond = pTable->pEntries[nSecond];
    Entry_14059C0A0 tTemp(static_cast<Entry_14059C0A0&&>(tFirst));
    tFirst = static_cast<Entry_14059C0A0&&>(tSecond);
    tSecond = static_cast<Entry_14059C0A0&&>(tTemp);
}

// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An optional value: destroyed only when present, then marked empty.
template<class T>
struct Optional_140B905F0
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140B905F0()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// A buffer with storage of its own after the header; a negative capacity means the storage is not owned.
template<unsigned long long N>
struct Buffer_140B905F0
{
    void* pData;
    long long nSize;
    long long nCapacity;
    char aStorage[N];

    ~Buffer_140B905F0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct alignas(8) Element_140B905F0
{
    char aData[0xB8];

    ~Element_140B905F0();   // 0x000000014005FB00
};

struct Record_140B905F0
{
    char unk0x00[0x10];
    Optional_140B905F0<Buffer_140B905F0<0x40>> tFirst;    // 0x10, flag at 0x68
    Optional_140B905F0<unsigned long long> tValue70;      // 0x70, flag at 0x78
    Optional_140B905F0<unsigned char> tValue80;           // 0x80, flag at 0x81
    Optional_140B905F0<unsigned short> tValue82;          // 0x82, flag at 0x84
    Optional_140B905F0<Buffer_140B905F0<0x38>> tSecond;   // 0x88, flag at 0xD8
    Optional_140B905F0<int> tValueE0;                     // 0xE0, flag at 0xE4
    Optional_140B905F0<unsigned char> tValueE8;           // 0xE8, flag at 0xE9
    char unk0xEA[0xF8 - 0xEA];
    Element_140B905F0 aElements[16];                      // 0xF8

    ~Record_140B905F0();
};

// The member-wise destruction.
// 0x0000000140B905F0
Record_140B905F0::~Record_140B905F0() = default;

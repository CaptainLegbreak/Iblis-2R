struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_00000001409AB290Strc;
void sub_00000001409AB290(sub_00000001409AB290Strc* p);   // 0x00000001409AB290
void sub_00000001409AB680(sub_00000001409AB290Strc* p);   // 0x00000001409AB680

extern const char g_0000000141761038[];   // 0x0000000141761038

// A growable buffer; a negative capacity means the storage is not owned.
struct Buffer_1409B4C60
{
    void* pData;
    long long nSize;
    long long nCapacity;

    ~Buffer_1409B4C60()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

// A counted reference to a pooled object.
struct Ref_1409B4C60
{
    sub_00000001409AB290Strc* pObject;

    ~Ref_1409B4C60()
    {
        if (pObject)
            sub_00000001409AB290(pObject);
    }

    void Reset()
    {
        if (pObject)
            sub_00000001409AB290(pObject);
        pObject = nullptr;
    }
};

struct Object_1409B4C60
{
    const void* pVtbl;                      // 0x00
    Ref_1409B4C60 tRef;                     // 0x08
    Buffer_1409B4C60 tFirst;                // 0x10
    char unk0x28[0xA8 - 0x28];
    Buffer_1409B4C60 tSecond;               // 0xA8

    ~Object_1409B4C60();
};

// Empties both buffers, closes and drops the pooled object, then lets the members go.
// 0x00000001409B4C60
Object_1409B4C60::~Object_1409B4C60()
{
    pVtbl = g_0000000141761038;
    tSecond.nSize = 0;
    tFirst.nSize = 0;
    if (tRef.pObject)
    {
        sub_00000001409AB680(tRef.pObject);
        tRef.Reset();
    }
}

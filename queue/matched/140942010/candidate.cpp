struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140938640Strc;
void sub_0000000140938640(sub_0000000140938640Strc* p);   // 0x0000000140938640
void sub_0000000140938A30(sub_0000000140938640Strc* p);   // 0x0000000140938A30

extern const char g_0000000141673DE8[];   // 0x0000000141673DE8

// A growable buffer; a negative capacity means the storage is not owned.
struct Buffer_140942010
{
    void* pData;
    long long nSize;
    long long nCapacity;

    ~Buffer_140942010()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

// A counted reference to a pooled object.
struct Ref_140942010
{
    sub_0000000140938640Strc* pObject;

    ~Ref_140942010()
    {
        if (pObject)
            sub_0000000140938640(pObject);
    }

    void Reset()
    {
        if (pObject)
            sub_0000000140938640(pObject);
        pObject = nullptr;
    }
};

struct Object_140942010
{
    const void* pVtbl;                      // 0x00
    Ref_140942010 tRef;                     // 0x08
    Buffer_140942010 tFirst;                // 0x10
    char unk0x28[0xA8 - 0x28];
    Buffer_140942010 tSecond;               // 0xA8

    ~Object_140942010();
};

// Empties both buffers, closes and drops the pooled object, then lets the members go.
// 0x0000000140942010
Object_140942010::~Object_140942010()
{
    pVtbl = g_0000000141673DE8;
    tSecond.nSize = 0;
    tFirst.nSize = 0;
    if (tRef.pObject)
    {
        sub_0000000140938A30(tRef.pObject);
        tRef.Reset();
    }
}

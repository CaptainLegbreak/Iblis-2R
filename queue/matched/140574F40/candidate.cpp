
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140574F40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};
struct Payload_1402A5F00
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    Payload_1402A5F00(Payload_1402A5F00&& other);   // 0x00000001402A5050

    ~Payload_1402A5F00()
    {
        if ((long long)*(unsigned long long*)((char*)this + 0x10) >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct __declspec(align(16)) Vec4_14057CBD0
{
    float x, y, z, w;
};

struct Vec2_14057CBD0
{
    float x, y;
};

struct Pair_14057CBD0
{
    int a, b;
};

struct Owned_14057CBD0
{
    void* p;

    Owned_14057CBD0(Owned_14057CBD0&& o) : p(o.p) { o.p = nullptr; }

    ~Owned_14057CBD0()
    {
        RefCount_140574F40* pRep = (RefCount_140574F40*)p;
        if (pRep)
        {
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Record_14057CBD0
{
    Payload_1402A5F00 sName;                     // 0x00
    Vec4_14057CBD0 aVectors[4];                 // 0xC0
    bool b100;                                  // 0x100
    Vec2_14057CBD0 t104;                        // 0x104
    int n10C;                                   // 0x10C
    Vec2_14057CBD0 t110;                        // 0x110
    int n118;                                   // 0x118
    bool b11C;                                  // 0x11C
    int n120;                                   // 0x120
    Pair_14057CBD0 t124;                        // 0x124
    long long n130;                             // 0x130
    Owned_14057CBD0 tOwned;                     // 0x138

    Record_14057CBD0(Record_14057CBD0&& o);   // 0x000000014057CBD0
    Record_14057CBD0& operator=(Record_14057CBD0&& o);   // 0x000000014057CCC0
};

struct Owner_140574F40
{
    char a00[0x38];
    Record_14057CBD0* pRecords;             // 0x38
    Record_14057CBD0* pEnd;                 // 0x40
};

// Removes a record by moving the last one into its place and dropping the last.
// 0x0000000140574F40
void sub_0000000140574F40(Owner_140574F40* pThis, unsigned long long nIndex)
{
    Record_14057CBD0 tLast(static_cast<Record_14057CBD0&&>(pThis->pEnd[-1]));
    pThis->pRecords[nIndex] = static_cast<Record_14057CBD0&&>(tLast);
    pThis->pEnd[-1].~Record_14057CBD0();
    --pThis->pEnd;
}

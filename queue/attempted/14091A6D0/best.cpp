// Move constructor: copies the header, moves a small vector of pointers with four inline slots (stealing the
// source's heap block, otherwise copying into the inline slots or an arena block), then copies the tail.
struct ArenaAllocator_14091A6D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Small_14091A6D0
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bFixed : 1;
        };
        unsigned long long nCapacityWord;
    };
    void* aInline[4];                       // 0x18
};

struct Bytes16_14091A6D0
{
    char a[16];
};

struct Object_14091A6D0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    bool b0C;                               // 0x0C
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    Bytes16_14091A6D0 t20;                  // 0x20
    Small_14091A6D0 tList;                  // 0x30
    Bytes16_14091A6D0 t68;                  // 0x68
    double f78;                             // 0x78

    Object_14091A6D0(Object_14091A6D0&& tOther);
};

// 0x000000014091A6D0
Object_14091A6D0::Object_14091A6D0(Object_14091A6D0&& tOther)
    : p00(tOther.p00), n08(tOther.n08), b0C(tOther.b0C), p10(tOther.p10), n18(tOther.n18), t20(tOther.t20)
{
    tList.pData = tList.aInline;
    tList.nSize = 0;
    tList.nCapacityWord = 0x8000000000000004;
    void** pSource = tOther.tList.pData;
    if (!tOther.tList.bFixed)
    {
        tList.nCapacityWord = 4;
        tList.pData = pSource;
        tList.nSize = tOther.tList.nSize;
        tList.nCapacityWord = tOther.tList.nCapacityWord & 0x7FFFFFFFFFFFFFFF;
        tOther.tList.nCapacityWord &= 0x8000000000000000;
        tOther.tList.pData = nullptr;
        tOther.tList.nSize = 0;
    }
    else
    {
        void** pEnd = pSource + tOther.tList.nSize;
        unsigned long long nCount = pEnd - pSource;
        if (nCount > 4)
        {
            void** pData;
            unsigned long long nBytes = nCount * sizeof(void*);
            if (nBytes)
                pData = (void**)reinterpret_cast<ArenaAllocator_14091A6D0*>(&g_0000000141D0CEA0)->Allocate(nBytes, 8);
            else
                pData = nullptr;
            tList.pData = pData;
            tList.nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
        }
        void** pOut = tList.pData;
        for (; pSource != pEnd; ++pSource, ++pOut)
            *pOut = *pSource;
        tList.nSize = nCount;
    }
    t68 = tOther.t68;
    f78 = tOther.f78;
}

void sub_000000014066C260(void* pList);   // 0x000000014066C260
void sub_000000014066B430(void* pObject);   // 0x000000014066B430

struct Table_14066B4D0
{
    void* aSlots[12];                           // 0x00
    unsigned long long nMask;                   // 0x60
    Table_14066B4D0* pFirst;                    // 0x68
    Table_14066B4D0* pLast;                     // 0x70
    unsigned long long nCount;                  // 0x78
    unsigned long long nUnknown80;              // 0x80

    Table_14066B4D0()
        : aSlots(), nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0)
    {
    }

    ~Table_14066B4D0()
    {
        sub_000000014066B430(this);
    }
};

struct List_14066B4D0
{
    void* pFirst;                               // 0x00
    void* pLast;                                // 0x08
    void* pEnd;                                 // 0x10

    List_14066B4D0()
        : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
    }

    ~List_14066B4D0()
    {
        sub_000000014066C260(this);
    }
};

struct Value_14066B4D0
{
    virtual ~Value_14066B4D0();
};

struct Registry_14066B4D0
{
    Table_14066B4D0 tTable;                     // 0x00
    List_14066B4D0 tList;                       // 0x88
    unsigned char aValue[0x40];                 // 0xA0
    bool bHasValue;                             // 0xE0

    Registry_14066B4D0()
        : bHasValue(false)
    {
    }

    ~Registry_14066B4D0()
    {
        if (bHasValue)
            reinterpret_cast<Value_14066B4D0*>(aValue)->~Value_14066B4D0();
        bHasValue = false;
    }
};

// Returns the registry, built on first use and torn down at exit.
// 0x000000014066B4D0
Registry_14066B4D0* sub_000000014066B4D0()
{
    static Registry_14066B4D0 s_tRegistry;
    return &s_tRegistry;
}

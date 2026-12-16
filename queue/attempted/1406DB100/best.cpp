void sub_00000001406DBE90(void* pList);   // 0x00000001406DBE90
void sub_00000001406DB060(void* pObject);   // 0x00000001406DB060

struct Table_1406DB100
{
    void* aSlots[12];                           // 0x00
    unsigned long long nMask;                   // 0x60
    Table_1406DB100* pFirst;                    // 0x68
    Table_1406DB100* pLast;                     // 0x70
    unsigned long long nCount;                  // 0x78
    unsigned long long nUnknown80;              // 0x80

    Table_1406DB100()
        : aSlots(), nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0)
    {
    }

    ~Table_1406DB100()
    {
        sub_00000001406DB060(this);
    }
};

struct List_1406DB100
{
    void* pFirst;                               // 0x00
    void* pLast;                                // 0x08
    void* pEnd;                                 // 0x10

    List_1406DB100()
        : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
    }

    ~List_1406DB100()
    {
        sub_00000001406DBE90(this);
    }
};

struct Value_1406DB100
{
    virtual ~Value_1406DB100();
};

struct Registry_1406DB100
{
    Table_1406DB100 tTable;                     // 0x00
    List_1406DB100 tList;                       // 0x88
    unsigned char aValue[0x40];                 // 0xA0
    bool bHasValue;                             // 0xE0

    Registry_1406DB100()
        : bHasValue(false)
    {
    }

    ~Registry_1406DB100()
    {
        if (bHasValue)
            reinterpret_cast<Value_1406DB100*>(aValue)->~Value_1406DB100();
        bHasValue = false;
    }
};

// Returns the registry, built on first use and torn down at exit.
// 0x00000001406DB100
Registry_1406DB100* sub_00000001406DB100()
{
    static Registry_1406DB100 s_tRegistry;
    return &s_tRegistry;
}

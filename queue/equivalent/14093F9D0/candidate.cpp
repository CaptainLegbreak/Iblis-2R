inline void* operator new(unsigned long long nSize, void* pWhere) noexcept { return pWhere; }

extern const char g_000000014175DD30[];   // 0x000000014175DD30
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Defaults_14093F9D0
{
    float aValues[6];
};
typedef __declspec(align(16)) Defaults_14093F9D0 AlignedDefaults_14093F9D0;
extern AlignedDefaults_14093F9D0 g_0000000141F96560;   // 0x0000000141F96560

struct Entry_14093F9D0
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned int nFlags;                    // 0x18
    Defaults_14093F9D0 tDefaults;           // 0x1C
    unsigned int aZero34[3];                // 0x34
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    unsigned int n50;                       // 0x50
    void* p58;                              // 0x58
    unsigned int n60;                       // 0x60

    Entry_14093F9D0()
    {
        nCapacity = 7;
        pVtbl = g_000000014175DD30;
        pData = 0;
        nFlags = 0;
        tDefaults = g_0000000141F96560;
        p48 = 0;
        n50 = 0;
        p58 = 0;
        n60 = 0;
        aZero34[0] = 0;
        aZero34[1] = 0;
        aZero34[2] = 0;
        p40 = 0;
    }
};

struct Handle_14093F9D0
{
    int nIndex;

    Handle_14093F9D0(int nIndexIn) : nIndex(nIndexIn) {}
};

struct EntryArray_14093F9D0
{
    Entry_14093F9D0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Handle_14093F9D0 sub_000000014093F9D0();
};

bool sub_00000001409445F0(EntryArray_14093F9D0* pArray, unsigned int nCount);   // 0x00000001409445F0

// Appends a default-constructed 0x68-byte entry, growing the storage by half plus eight when full, and returns its
// index; the invalid handle when the storage can't grow.
// 0x000000014093F9D0
Handle_14093F9D0 EntryArray_14093F9D0::sub_000000014093F9D0()
{
    EntryArray_14093F9D0* pArray = this;
    const unsigned int nIndex = pArray->nSize;
    const unsigned int nNewSize = nIndex + 1;
    if (nIndex >= pArray->nCapacity)
    {
        unsigned int nNewCapacity;
        if (!nNewSize)
            nNewCapacity = 8;
        else
        {
            nNewCapacity = nNewSize + nNewSize / 2 + 8;
            if (nNewCapacity < nNewSize)
                return Handle_14093F9D0(g_0000000141D38140);
        }
        if (!sub_00000001409445F0(pArray, nNewCapacity))
            return Handle_14093F9D0(g_0000000141D38140);
    }
    pArray->nSize = nNewSize;
    new (&pArray->pData[nIndex]) Entry_14093F9D0();
    return Handle_14093F9D0(nIndex);
}

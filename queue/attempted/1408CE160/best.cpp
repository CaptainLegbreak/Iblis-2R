inline void* operator new(unsigned long long nSize, void* pWhere) noexcept { return pWhere; }

extern const char g_0000000141670FA0[];   // 0x0000000141670FA0
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Defaults_1408CE160
{
    float aValues[6];
};
typedef __declspec(align(16)) Defaults_1408CE160 AlignedDefaults_1408CE160;
extern AlignedDefaults_1408CE160 g_0000000141EA7150;   // 0x0000000141EA7150

struct Entry_1408CE160
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned int nFlags;                    // 0x18
    Defaults_1408CE160 tDefaults;           // 0x1C
    unsigned int aZero34[3];                // 0x34
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    unsigned int n50;                       // 0x50
    void* p58;                              // 0x58
    unsigned int n60;                       // 0x60

    Entry_1408CE160()
    {
        nCapacity = 7;
        pVtbl = g_0000000141670FA0;
        pData = 0;
        nFlags = 0;
        tDefaults = g_0000000141EA7150;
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

struct Handle_1408CE160
{
    int nIndex;

    Handle_1408CE160(int nIndexIn) : nIndex(nIndexIn) {}
};

struct EntryArray_1408CE160
{
    Entry_1408CE160* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Handle_1408CE160 sub_00000001408CE160();
};

bool sub_00000001408D2CC0(EntryArray_1408CE160* pArray, unsigned int nCount);   // 0x00000001408D2CC0

// Appends a default-constructed 0x68-byte entry, growing the storage by half plus eight when full, and returns its
// index; the invalid handle when the storage can't grow.
// 0x00000001408CE160
Handle_1408CE160 EntryArray_1408CE160::sub_00000001408CE160()
{
    EntryArray_1408CE160* pArray = this;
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
                return Handle_1408CE160(g_0000000141C48F60);
        }
        if (!sub_00000001408D2CC0(pArray, nNewCapacity))
            return Handle_1408CE160(g_0000000141C48F60);
    }
    pArray->nSize = nNewSize;
    new (&pArray->pData[nIndex]) Entry_1408CE160();
    return Handle_1408CE160(nIndex);
}

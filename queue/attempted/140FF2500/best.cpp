extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// Eight bytes that start out zero.
struct Pair_140FF2500
{
    float fX, fY;
    Pair_140FF2500() { *(unsigned long long*)this = 0; }
};

// Two 16-byte halves that start out zero.
struct Block_140FF2500
{
    char a[32];
    Block_140FF2500() { ((unsigned long long*)a)[0] = 0; ((unsigned long long*)a)[1] = 0; ((unsigned long long*)a)[2] = 0; ((unsigned long long*)a)[3] = 0; }
};

struct Block16_140FF2500
{
    unsigned long long a, b;
};

struct Style_140FF2500
{
    char pad00[0x18];
    unsigned long long aRange[2];        // 0x18
    Pair_140FF2500 tOffset;              // 0x28
    int nCount;                          // 0x30
    unsigned int nFlags;                 // 0x34
    Block_140FF2500 tBlock;              // 0x38
    SharedRef_0000000140614050 tFont;    // 0x58
    int nSize;                           // 0x60
    char pad64[8];
    char aName[4];                       // 0x6C

    void Reset();
    void Apply(const void* pSource);     // 0x0000000140FF2270
    void Refresh();                      // 0x0000000140FF2490
};

extern char g_0000000142091C90[];   // 0x0000000142091C90

// Clears the style, reapplies its own settings and then the defaults.
// 0x0000000140FF2500
void Style_140FF2500::Reset()
{
    *(Block16_140FF2500*)aRange = Block16_140FF2500();
    tOffset = Pair_140FF2500();
    nCount = 0;
    sub_000000014061D0E0(&tFont, nullptr);
    nSize = 0;
    nFlags = 0;
    tBlock = Block_140FF2500();
    Apply(aName);
    nFlags &= 0xFFFFFCF0;
    Refresh();
    Apply(g_0000000142091C90);
}

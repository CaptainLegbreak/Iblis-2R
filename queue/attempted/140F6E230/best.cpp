extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// Eight bytes that start out zero.
struct Pair_140F6E230
{
    float fX, fY;
    Pair_140F6E230() { *(unsigned long long*)this = 0; }
};

// Two 16-byte halves that start out zero.
struct Block_140F6E230
{
    char a[32];
    Block_140F6E230() { ((unsigned long long*)a)[0] = 0; ((unsigned long long*)a)[1] = 0; ((unsigned long long*)a)[2] = 0; ((unsigned long long*)a)[3] = 0; }
};

struct Block16_140F6E230
{
    unsigned long long a, b;
};

struct Style_140F6E230
{
    char pad00[0x18];
    unsigned long long aRange[2];        // 0x18
    Pair_140F6E230 tOffset;              // 0x28
    int nCount;                          // 0x30
    unsigned int nFlags;                 // 0x34
    Block_140F6E230 tBlock;              // 0x38
    SharedRef_00000001405A5060 tFont;    // 0x58
    int nSize;                           // 0x60
    char pad64[8];
    char aName[4];                       // 0x6C

    void Reset();
    void Apply(const void* pSource);     // 0x0000000140F6DFA0
    void Refresh();                      // 0x0000000140F6E1C0
};

extern char g_0000000141FA2680[];   // 0x0000000141FA2680

// Clears the style, reapplies its own settings and then the defaults.
// 0x0000000140F6E230
void Style_140F6E230::Reset()
{
    *(Block16_140F6E230*)aRange = Block16_140F6E230();
    tOffset = Pair_140F6E230();
    nCount = 0;
    sub_00000001405AD780(&tFont, nullptr);
    nSize = 0;
    nFlags = 0;
    tBlock = Block_140F6E230();
    Apply(aName);
    nFlags &= 0xFFFFFCF0;
    Refresh();
    Apply(g_0000000141FA2680);
}

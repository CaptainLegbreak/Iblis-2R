struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14005CEA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
String_14005CEA0* sub_000000014005ECC0(String_14005CEA0* pString, const char* pFormat, ...);   // 0x000000014005ECC0

// The string with its 16-byte local buffer, empty.
struct LocalString_14063BA80 : String_14005CEA0
{
    char aBuffer[16];                           // 0x18

    LocalString_14063BA80()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
    ~LocalString_14063BA80()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
inline bool SpriteMode_1405FC1C0() {if(g_0000000141E076A8)return g_0000000141E076A8->bEnabled;return g_0000000141DEF328>0.0f;}

extern long long g_0000000141C817A8; // 0x141C817A8
extern const char g_0000000141657740[];   // 0x0000000141657740

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Panel_140607800
{
    char aUnknown000[0x88];
    char aText[0x28];             // 0x088
    void sub_0000000140607800();  // 0x0000000140607800
};

struct Counter_14063BA80
{
    char pad0[0x168];
    Panel_140607800* pLabel;      // 0x168

    void SetCount(long long nCount);
};

// Shows the count in its label (keeping the largest count seen).
// 0x000000014063BA80
void Counter_14063BA80::SetCount(long long nCount)
{
    if (nCount > g_0000000141C817A8)
        g_0000000141C817A8 = nCount;
    LocalString_14063BA80 tText;
    sub_000000014005ECC0(&tText, !SpriteMode_1405FC1C0() ? "%d" : g_0000000141657740, nCount);
    if (Panel_140607800* pLabel = this->pLabel)
    {
        ((String_1400357E0*)(pLabel->aText))->assign(tText.pData, tText.nSize);
        pLabel->sub_0000000140607800();
    }
}

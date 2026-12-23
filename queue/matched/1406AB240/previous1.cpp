struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14005CEC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
String_14005CEC0* sub_000000014005EE10(String_14005CEC0* pString, const char* pFormat, ...);   // 0x000000014005EE10

// The string with its 16-byte local buffer, empty.
struct LocalString_1406AB240 : String_14005CEC0
{
    char aBuffer[16];                           // 0x18

    LocalString_1406AB240()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
    ~LocalString_1406AB240()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
inline bool SpriteMode_14066BB00() {if(g_0000000141EF6910)return g_0000000141EF6910->bEnabled;return g_0000000141EDE590>0.0f;}

extern long long g_0000000141D709B8; // 0x141D709B8
// iblis: differs a signed count here: the update is a signed max (cmovg), which a void* compare cannot give
extern const char g_0000000141744310[];   // 0x0000000141744310

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Panel_1406770C0
{
    char aUnknown000[0x88];
    char aText[0x28];             // 0x088
    void sub_00000001406770C0();  // 0x00000001406770C0
};

struct Counter_1406AB240
{
    char pad0[0x168];
    Panel_1406770C0* pLabel;      // 0x168

    void SetCount(long long nCount);
};

// Shows the count in its label (keeping the largest count seen).
// 0x00000001406AB240
void Counter_1406AB240::SetCount(long long nCount)
{
    if (nCount > g_0000000141D709B8)
        g_0000000141D709B8 = nCount;
    LocalString_1406AB240 tText;
    sub_000000014005EE10(&tText, !SpriteMode_14066BB00() ? "%d" : g_0000000141744310, nCount);
    if (Panel_1406770C0* pLabel = this->pLabel)
    {
        sub_0000000140069E00(pLabel->aText, tText.pData, tText.nSize);
        pLabel->sub_00000001406770C0();
    }
}

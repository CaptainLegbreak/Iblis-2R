extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the tree's name comes from one unit's member operator= (0x140C46120); 256 units call it as this plain string assign

// The string 0x140BC5040 returns; bit 63 of the capacity marks the inline buffer.
struct String_140BC5040
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bLocal : 1;
    char aBuffer[0x10];
    ~String_140BC5040()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
String_140BC5040 sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void* pSource);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The text element the countdown writes into (0x1406770C0 rebuilds its text).
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};

struct IWidget_1406B9F20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
};

struct Widget_1406B9F20 : IWidget_1406B9F20
{
    char aPad08[0x48];
    bool bActive;                           // 0x50
    char aPad51[7];
    Widget_1406B9F20** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};

// A countdown: shows the seconds left and tells the UI when the time is up.
struct Countdown_1406B9F20 : Widget_1406B9F20
{
    char aPad68[0x20];
    float fDuration;                        // 0x88
    unsigned int nStartTick;                // 0x8C
    IWidget_1406B9F20 tLabel;               // 0x90
    char aPad98[0x80];
    char tText[0x1B0];                      // 0x118
    char tEvent[8];                         // 0x2C8

    void Update() override;
    void SetText(const String_140BC5040& tNew)
    {
        sub_0000000140069E00(tText, tNew.pData, tNew.nSize);
        ((Panel_1406770C0*)&tLabel)->sub_00000001406770C0();
    }
};

// 0x00000001406B9F20
void Countdown_1406B9F20::Update()
{
    unsigned int nNow = GetTickCount();
    float fTotal = fDuration;
    unsigned int nElapsed = nNow - nStartTick;
    SetText(sub_0000000140BC5040((int)(fTotal - (float)nElapsed / 1000.0f)));
    if ((float)(nNow - nStartTick) / 1000.0f > fDuration && g_0000000141EF6910)
        g_0000000141EF6910->Notify(tEvent);
    tLabel.Update();
    if (bActive)
    {
        for (Widget_1406B9F20** pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bActive)
                (*pp)->Update();
        }
    }
}

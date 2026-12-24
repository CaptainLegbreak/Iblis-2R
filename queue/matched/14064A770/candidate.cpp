extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the tree's name comes from one unit's member operator= (0x140BCACF0); 256 units call it as this plain string assign

// The string 0x140B4AD00 returns; bit 63 of the capacity marks the inline buffer.
struct String_140B4AD00
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bLocal : 1;
    char aBuffer[0x10];
    ~String_140B4AD00()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
String_140B4AD00 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void* pSource);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The text element the countdown writes into (0x140607800 rebuilds its text).
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};

struct IWidget_14064A770
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
};

struct Widget_14064A770 : IWidget_14064A770
{
    char aPad08[0x48];
    bool bActive;                           // 0x50
    char aPad51[7];
    Widget_14064A770** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};

// A countdown: shows the seconds left and tells the UI when the time is up.
struct Countdown_14064A770 : Widget_14064A770
{
    char aPad68[0x20];
    float fDuration;                        // 0x88
    unsigned int nStartTick;                // 0x8C
    IWidget_14064A770 tLabel;               // 0x90
    char aPad98[0x80];
    char tText[0x1B0];                      // 0x118
    char tEvent[8];                         // 0x2C8

    void Update() override;
    void SetText(const String_140B4AD00& tNew)
    {
        sub_00000001400648B0(tText, tNew.pData, tNew.nSize);
        ((Panel_140607800*)&tLabel)->sub_0000000140607800();
    }
};

// 0x000000014064A770
void Countdown_14064A770::Update()
{
    unsigned int nNow = GetTickCount();
    float fTotal = fDuration;
    unsigned int nElapsed = nNow - nStartTick;
    SetText(sub_0000000140B4AD00((int)(fTotal - (float)nElapsed / 1000.0f)));
    if ((float)(nNow - nStartTick) / 1000.0f > fDuration && g_0000000141E076A8)
        g_0000000141E076A8->Notify(tEvent);
    tLabel.Update();
    if (bActive)
    {
        for (Widget_14064A770** pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bActive)
                (*pp)->Update();
        }
    }
}

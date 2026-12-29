typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);
extern unsigned long long g_0000000141E07698;   // 0x0000000141E07698
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08
    D2UIRectStrc() = default;
    D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {}
};
float sub_00000001405E6500();   // 0x00000001405E6500
D2UIRectStrc sub_00000001405E65F0(float fScale);   // 0x00000001405E65F0
struct sub_0000000140C8C110Entry
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
    void* p08;                              // 0x08
    unsigned int nHas;                      // 0x10
    char pad14[0x0C];
    int nX;                                 // 0x20
    int nY;                                 // 0x24
    int nUp;                                // 0x28
    int nWidth;                             // 0x2C
    int nHeight;                            // 0x30
    int n34;                                // 0x34
    int nState;                             // 0x38

    void SetX(int n) { nHas |= 2; nX = n; }
    void SetY(int n) { nHas |= 4; nY = n; }
    void SetUp(int n) { nHas |= 8; nUp = n; }
    void SetWidth(int n) { nHas |= 0x10; nWidth = n; }
    void SetHeight(int n) { nHas |= 0x20; nHeight = n; }
};
struct Pool_1405E7A60;
sub_0000000140C8C110Entry* sub_00000001405E7A60(Pool_1405E7A60* p);   // 0x00000001405E7A60
struct Manager_C84210
{
    char pad000[0x6D0];
    char tMouse;                            // 0x6D0
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160
inline unsigned long long Now()
{
    __int64 nCounter;
    QueryPerformanceCounter(&nCounter);
    const unsigned long long nTicks = nCounter;
    const unsigned long long nFrequency = g_0000000141C2D860();
    return (nTicks / nFrequency) * 1000000000 + (nTicks % nFrequency) * 1000000000 / nFrequency;
}
inline D2UIRectStrc GetScreen()
{
    if (g_0000000141E076A8)
        return sub_00000001405E65F0(sub_00000001405E6500());
    return D2UIRectStrc(0, 0, 0, 0);
}

// Tells where a mouse button went down or up, once a minute at most.
// 0x00000001405E3A20
void sub_00000001405E3A20(int nX, int nY, bool bDown)
{
    const unsigned long long nNow = Now();
    if (static_cast<long long>(nNow - g_0000000141E07698) >= 60000000000)
    {
        sub_0000000140C8C110Entry* pEntry = sub_00000001405E7A60(reinterpret_cast<Pool_1405E7A60*>(&sub_0000000140C088E0()->tMouse));
        pEntry->nState = 0;
        pEntry->Clear();
        pEntry->SetX(nX);
        pEntry->SetY(nY);
        pEntry->SetUp(!bDown);
        const D2UIPointStrc tSize = GetScreen().tSize;
        pEntry->SetWidth(tSize.nX);
        pEntry->SetHeight(tSize.nY);
        pEntry->nState = 2;
        sub_0000000140C1A160(6);
        g_0000000141E07698 = nNow;
    }
}

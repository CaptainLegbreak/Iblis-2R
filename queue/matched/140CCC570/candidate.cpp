union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// A time in nanoseconds.
struct Time_140CCC570
{
    long long n;
};
inline Time_140CCC570 operator-(const Time_140CCC570& a, const Time_140CCC570& b) { Time_140CCC570 t; t.n = a.n - b.n; return t; }
inline Time_140CCC570 AsTime(long long n) { Time_140CCC570 t; t.n = n; return t; }
inline long long NowInNanoseconds()
{
    _LARGE_INTEGER tCount;
    QueryPerformanceCounter(&tCount);
    const unsigned long long nCount = tCount.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCount / nFrequency;
    const unsigned long long nRest = nCount % nFrequency;
    return nWhole * 1000000000 + nRest * 1000000000 / nFrequency;
}

// What a widget does when it is used: two words, both set when there is something to call.
struct Action_140CCC570
{
    void* pObject;                          // 0x00
    void* pfn;                              // 0x08
};
struct UI
{
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void Run(const Action_140CCC570& tAction);   // +0x20
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct D2UIScrollStrc
{
    float sub_0000000140CCBED0() const;   // 0x0000000140CCBED0
};
struct Widget_140CCC570
{
    virtual void V00();
    virtual void V08();
    virtual void Update();                  // +0x10
    char a08[0x48];
    bool bActive;                           // 0x50
    char a51[7];
    Widget_140CCC570** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};
struct Slider_140CCC420 : Widget_140CCC570
{
    char a68[0xC0 - 0x68];
    float fValue;                           // 0xC0
    char aC4[8];
    float fTopSpeed;                        // 0xCC
    float fGrowth;                          // 0xD0
    char aD4[4];
    Action_140CCC570 tAction;               // 0xD8
    char aE8[0x180 - 0xE8];
    long long nTime;                        // 0x180
    bool bFaster;                           // 0x188
    float fSpeed;                           // 0x18C

    void sub_0000000140CCC330();   // 0x0000000140CCC330
    void Set(float fNewValue, void* pNewTarget);   // 0x0000000140CCC420
    void sub_0000000140CCC570();   // 0x0000000140CCC570
};
template <class T> inline const T& Lesser(const T& a, const T& b) { return b < a ? b : a; }

// Moves the slider on by the time that went by, half a second at most, faster and faster if it is set to; runs its action at the end of the way.
// 0x0000000140CCC570
void Slider_140CCC420::sub_0000000140CCC570()
{
    sub_0000000140CCC330();
    const Time_140CCC570 tNow = AsTime(NowInNanoseconds());
    const long long nNow = tNow.n;
    const float fPassed = (float)(Lesser((tNow - AsTime(nTime)).n, 500000000ll) / 1000000000.0);
    if (bFaster)
        fSpeed = Lesser(fTopSpeed, fSpeed * fGrowth * fPassed + fSpeed);
    Set(fSpeed * fPassed + fValue, (void*)nNow);
    if (((const D2UIScrollStrc*)this)->sub_0000000140CCBED0() >= 1.0f && tAction.pObject && tAction.pfn && g_0000000141E076A8)
        g_0000000141E076A8->Run(tAction);
    if (bActive)
    {
        Widget_140CCC570** const ppEnd = ppChildren + nChildren;
        for (Widget_140CCC570** pp = ppChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bActive)
                (*pp)->Update();
        }
    }
}

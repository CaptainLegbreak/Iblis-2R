#include <math.h>

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141C2D860_Fn)();
extern sub_0000000141C2D860_Fn g_0000000141C2D860;   // 0x0000000141C2D860

static inline unsigned long long GetTimeNs_1401A1C20()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141C2D860());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct Vector2_1401A1C20
{
    float x;
    float y;
};

struct Button_1401A1C20
{
    virtual void Slot0();
    virtual void Update(unsigned long long nNow);
    virtual void Slot2();
    virtual void OnPress();
    virtual void OnRelease();

    char aPad08[0x20 - 0x08];
    bool bState20;                      // 0x20
    char aPad21[0x40 - 0x21];
    unsigned long long nPressTime;      // 0x40
    bool bDown;                         // 0x48
    bool bState49;                      // 0x49
};

struct Binding_1401A1C20
{
    Binding_1401A1C20* pNext;           // 0x00
    int nDirection;                     // 0x08: 0 up, 1 down, 2 left, 3 right
    Button_1401A1C20* pButton;          // 0x10
};

struct Iterator_1401A1C20
{
    Binding_1401A1C20* pNode;
    Binding_1401A1C20** ppBucket;
    Binding_1401A1C20** ppEnd;

    Iterator_1401A1C20(Binding_1401A1C20** ppFirst, Binding_1401A1C20** ppLast)
        : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        while (!pNode && ++ppBucket < ppEnd)
            pNode = *ppBucket;
    }

    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        while (!pNode && ++ppBucket < ppEnd)
            pNode = *ppBucket;
    }
};

struct Stick_1401A1C20
{
    char aPad00[0x08];
    unsigned long long nBuckets;        // 0x08
    Binding_1401A1C20** ppBuckets;      // 0x10
    char aPad18[0x28 - 0x18];
    bool bWaitForCenter;                // 0x28

    void Update(bool bReset, Vector2_1401A1C20 vStick);
};

// Turns the stick position into presses and releases of the four direction buttons bound to it.
// 0x00000001401A1C20
void Stick_1401A1C20::Update(bool bReset, Vector2_1401A1C20 vStick)
{
    unsigned long long nNow = GetTimeNs_1401A1C20();
    float x, y;
    if (bReset)
    {
        x = 0.0f;
        y = 0.0f;
    }
    else
    {
        x = vStick.x;
        y = vStick.y;
        if (!(fabsf(x) >= 0.5f || fabsf(y) >= 0.5f))
        {
            if (bWaitForCenter)
                bWaitForCenter = false;
        }
    }
    if (bWaitForCenter)
    {
        x = 0.0f;
        y = 0.0f;
    }

    if (!ppBuckets)
        return;
    for (Iterator_1401A1C20 it(ppBuckets, ppBuckets + nBuckets); it.pNode; it.Next())
    {
        bool bPressed;
        switch (it.pNode->nDirection)
        {
        case 0: bPressed = y >= 0.5f; break;
        case 1: bPressed = -y >= 0.5f; break;
        case 2: bPressed = -x >= 0.5f; break;
        case 3: bPressed = x >= 0.5f; break;
        default: continue;
        }
        Button_1401A1C20* pButton = it.pNode->pButton;
        if (bPressed)
        {
            if (!pButton->bDown)
            {
                pButton->OnPress();
                pButton->nPressTime = nNow;
            }
        }
        else if (pButton->bDown)
        {
            pButton->OnRelease();
            pButton->nPressTime = 0;
            pButton->bState20 = pButton->bState49;
        }
        pButton->bDown = bPressed;
        pButton->Update(nNow);
    }
}

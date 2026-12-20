#include <string.h>
#include <initializer_list>

#pragma function(memcpy)

struct Vector2_140649370
{
    float fX;                           // 0x00
    float fY;                           // 0x04
};

struct Curve_140649370
{
    Vector2_140649370* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10, top bit: pData is the inline storage
    Vector2_140649370 aInline[5];       // 0x18

    Curve_140649370(std::initializer_list<Vector2_140649370> tList)
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x8000000000000005ull;
        memcpy(pData, tList.begin(), (char*)tList.end() - (char*)tList.begin());
        nSize = tList.size();
    }
};

struct Settings_140649370
{
    void* p00 = 0;                      // 0x00
    void* p08 = 0;                      // 0x08
    float fScale = -1.0f;               // 0x10
    int nUnknown14 = 0;                 // 0x14
    float fDistance = 320.0f;           // 0x18
    float fStep = 0.003125f;            // 0x1C
    float fFactor = 0.4310523f;         // 0x20
    float fBlend = 0.8f;                // 0x24
    float fRange = 2000.0f;             // 0x28
    float fWeight = 1.0f;               // 0x2C
    int nCount = 20;                    // 0x30
    short nMin = 4;                     // 0x34
    short nMax = 12;                    // 0x36
    float fFade = 0.8f;                 // 0x38
    float fHalf = 0.5f;                 // 0x3C
    Curve_140649370 tCurve = {{60.0f, 400.0f}, {60.0f, 700.0f}, {200.0f, 1000.0f}, {400.0f, 1500.0f}, {2000.0f, 2000.0f}};   // 0x40

    Settings_140649370();
};

// Sets the defaults and fills the curve with its five default points.
// 0x0000000140649370
Settings_140649370::Settings_140649370()
{
}

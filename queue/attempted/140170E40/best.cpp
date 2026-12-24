// Client sound: picks a sound's name by the listener distance: the far name past the settings' far distance, the middle
// name past its middle distance, else the near name.

#include <xmmintrin.h>

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A string with a 0x9A-character buffer of its own (the capacity's top bit marks that buffer), as 0x14025D300's.
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    __forceinline String_14025D300(const char* pText, unsigned long long nLength)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
        nCapacity = 0x9A;
        bNotOwned = 1;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

struct Vec3_140875340
{
    float x;
    float y;
    float z;
};

struct Vector_140170E40
{
    __m128 v;

    float X() const { return _mm_cvtss_f32(v); }
    float Y() const { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55)); }
    float Z() const { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xAA)); }
};

struct Emitter_140170E40
{
    char unk0x00[0x70];
    Vector_140170E40 tOffset;                   // 0x70
};

struct Sound_140170E40
{
    char unk0x00[0x28];
    const char* pNearName;                      // 0x28
    unsigned long long nNearLength;             // 0x30
    char unk0x38[0x70 - 0x38];
    const char* pMiddleName;                    // 0x70
    unsigned long long nMiddleLength;           // 0x78
    char unk0x80[0xB8 - 0x80];
    const char* pFarName;                       // 0xB8
    unsigned long long nFarLength;              // 0xC0
};

struct Settings_140170E40
{
    char unk0x00[0x48];
    float fFarDistance;                         // 0x48
    float fMiddleDistance;                      // 0x4C
};

struct Sky_140875340;
void sub_0000000140875340(Sky_140875340* pSky, Vec3_140875340* pColor, float* pLength);   // 0x0000000140875340
// iblis: differs here it normalises the offset and returns its length
Settings_140170E40* sub_00000001404D6780();   // 0x00000001404D6780

// 0x0000000140170E40
String_14025D300 sub_0000000140170E40(Emitter_140170E40* pEmitter, Sound_140170E40* pSound)
{
    Vec3_140875340 tOffset = { pEmitter->tOffset.X(), pEmitter->tOffset.Y(), pEmitter->tOffset.Z() };
    Vec3_140875340 tDirection;
    float fDistance;
    sub_0000000140875340((Sky_140875340*)&tOffset, &tDirection, &fDistance);
    if (fDistance >= sub_00000001404D6780()->fFarDistance)
        return String_14025D300(pSound->pFarName, pSound->nFarLength);
    if (fDistance >= sub_00000001404D6780()->fMiddleDistance)
        return String_14025D300(pSound->pMiddleName, pSound->nMiddleLength);
    return String_14025D300(pSound->pNearName, pSound->nNearLength);
}

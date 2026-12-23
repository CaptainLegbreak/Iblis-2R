// Client sound: picks a sound's name by the listener distance: the far name past the settings' far distance, the middle
// name past its middle distance, else the near name.

#include <xmmintrin.h>

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_140035890
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};

// A string with a 0x9A-character buffer of its own (the capacity's top bit marks that buffer), as 0x1402A5050's.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    __forceinline String_1402A5050(const char* pText, unsigned long long nLength)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
        nCapacity = 0x9A;
        bNotOwned = 1;
        ((String_140035890*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

struct Vec3_1408E6770
{
    float x;
    float y;
    float z;
};

struct Vector_1401AE790
{
    __m128 v;

    float X() const { return _mm_cvtss_f32(v); }
    float Y() const { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55)); }
    float Z() const { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xAA)); }
};

struct Emitter_1401AE790
{
    char unk0x00[0x70];
    Vector_1401AE790 tOffset;                   // 0x70
};

struct Sound_1401AE790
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

struct Settings_1401AE790
{
    char unk0x00[0x48];
    float fFarDistance;                         // 0x48
    float fMiddleDistance;                      // 0x4C
};

struct Sky_1408E6770;
void sub_00000001408E6770(Sky_1408E6770* pSky, Vec3_1408E6770* pColor, float* pLength);   // 0x00000001408E6770
// iblis: differs here it normalises the offset and returns its length
Settings_1401AE790* sub_0000000140544FD0();   // 0x0000000140544FD0

// 0x00000001401AE790
String_1402A5050 sub_00000001401AE790(Emitter_1401AE790* pEmitter, Sound_1401AE790* pSound)
{
    Vec3_1408E6770 tOffset = { pEmitter->tOffset.X(), pEmitter->tOffset.Y(), pEmitter->tOffset.Z() };
    Vec3_1408E6770 tDirection;
    float fDistance;
    sub_00000001408E6770((Sky_1408E6770*)&tOffset, &tDirection, &fDistance);
    if (fDistance >= sub_0000000140544FD0()->fFarDistance)
        return String_1402A5050(pSound->pFarName, pSound->nFarLength);
    if (fDistance >= sub_0000000140544FD0()->fMiddleDistance)
        return String_1402A5050(pSound->pMiddleName, pSound->nMiddleLength);
    return String_1402A5050(pSound->pNearName, pSound->nNearLength);
}

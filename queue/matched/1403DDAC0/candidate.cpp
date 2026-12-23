// Clamps the value at +0x18F58 into [1, max(1, limit)], where the limit comes from the record for the two ids, and returns it.
#include <cstdint>

struct Defaults_1402C4160
{
    int n00;                                // 0x00
    int nLimit;                             // 0x04
};
Defaults_1402C4160* sub_00000001402C4160(uint8_t nVersion, int nIndex);   // 0x00000001402C4160

struct Object_1403DDAC0
{
    char unk0x000[0x104];
    unsigned char nId2;                     // 0x104
    char unk0x105;
    unsigned char nId1;                     // 0x106
    char unk0x107[0x18F58 - 0x107];
    int nValue;                             // 0x18F58
};

template <class T> inline const T& Max_1403DDAC0(const T& a, const T& b) { return a < b ? b : a; }
template <class T> inline const T& Clamp_1403DDAC0(const T& v, const T& lo, const T& hi) { return v < lo ? lo : v > hi ? hi : v; }

// 0x00000001403DDAC0
int sub_00000001403DDAC0(Object_1403DDAC0* pThis)
{
    Defaults_1402C4160* pRecord = sub_00000001402C4160(pThis->nId1, pThis->nId2);
    int nLimit = pRecord ? pRecord->nLimit : 0;
    int nOne = 1;
    pThis->nValue = Clamp_1403DDAC0(pThis->nValue, nOne, Max_1403DDAC0(nOne, nLimit));
    return pThis->nValue;
}

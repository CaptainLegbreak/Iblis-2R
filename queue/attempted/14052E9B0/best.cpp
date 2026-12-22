#include <new>

struct Transform_14052E9B0
{
    float fScaleX = 1.0f;           // 0x00
    float fScaleY = 1.0f;           // 0x04
    float aRow0[2] = { 1.0f, 0.0f };    // 0x08
    float aRow1[2] = { 1.0f, 0.0f };    // 0x10
    float fPad18 = 0.0f;            // 0x18
    float aRow2[2] = { 1.0f, 0.0f };    // 0x1C
    float fPad24 = 0.0f;            // 0x24
    bool bFlag28 = false;           // 0x28
    bool bFlag29 = false;           // 0x29
    bool bFlag2A = false;           // 0x2A
    bool bFlag2B = false;           // 0x2B
};

struct Vector_14052E9B0
{
    Transform_14052E9B0* pBegin;    // 0x00
    Transform_14052E9B0* pEnd;      // 0x08
    Transform_14052E9B0* pCap;      // 0x10

    Transform_14052E9B0* sub_000000014053B9D0(Transform_14052E9B0* pWhere);   // 0x000000014053B9D0

    void EmplaceBack()
    {
        if (pEnd == pCap) {
            sub_000000014053B9D0(pEnd);
        } else {
            new (pEnd) Transform_14052E9B0();
            ++pEnd;
        }
    }
};

struct Registry_14052E9B0;
struct Delegate_14052E9B0
{
    void (*pfnCall)(void* pPayload, Registry_14052E9B0& tRegistry, unsigned int nEntity);   // 0x00
    void* pPayload;                 // 0x08
};

struct Storage_14052E9B0
{
    void* pVtbl;                    // 0x00
    unsigned int** ppSparse;        // 0x08
    char pad10[0x28];
    Vector_14052E9B0 tPacked;       // 0x38
    Delegate_14052E9B0* pConstructBegin;    // 0x50
    Delegate_14052E9B0* pConstructEnd;      // 0x58

    void sub_00000001405394F0(unsigned int nEntity);   // 0x00000001405394F0
    Transform_14052E9B0& sub_000000014052E9B0(Registry_14052E9B0& tRegistry, unsigned int nEntity);
};


// 0x000000014052E9B0
Transform_14052E9B0& Storage_14052E9B0::sub_000000014052E9B0(Registry_14052E9B0& tRegistry, unsigned int nEntity)
{
    tPacked.EmplaceBack();
    sub_00000001405394F0(nEntity);
    for (Delegate_14052E9B0* p = pConstructBegin; p != pConstructEnd; ++p)
        p->pfnCall(p->pPayload, tRegistry, nEntity);
    return tPacked.pBegin[ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

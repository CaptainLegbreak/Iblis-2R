extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Vec3_140947540 { float x, y, z; };
struct Vec2_140947540 { float x, y; };
struct Quad_140947540 { float a[4]; };

// Widened from a Vec3; w is left unset.
struct Vec4_140947540
{
    Vec3_140947540 xyz;
    float w;
    Vec4_140947540() {}
    Vec4_140947540(const Vec3_140947540& v) { memcpy(&xyz, &v, sizeof(v)); }
};

struct Source_140947540
{
    char unk0x000[0x410];
    Vec3_140947540 vA;              // 0x410
    char unk0x41C[0x04];
    Vec3_140947540 vB;              // 0x420
    char unk0x42C[0x4B0 - 0x42C];
    int nC;                         // 0x4B0
    int nD;                         // 0x4B4
    Quad_140947540 tE;              // 0x4B8
    Vec2_140947540 tF;              // 0x4C8
    char unk0x4D0[0x0C];
    int nG;                         // 0x4DC
    int nH;                         // 0x4E0
};

struct Entry_140947540
{
    char unk0x00[0x08];
    Source_140947540* pSource;      // 0x08
    int nC;                         // 0x10
    int nD;                         // 0x14
    char unk0x18[0x04];
    Quad_140947540 tE;              // 0x1C
    Vec2_140947540 tF;              // 0x2C
    int nG;                         // 0x34
    int nH;                         // 0x38
    char unk0x3C[0x0C];
    Vec4_140947540 vA;              // 0x48
    Vec4_140947540 vB;              // 0x58
};

struct Index_140947540
{
    int nIndex;
};

struct Array_140947540
{
    Entry_140947540* pData;         // 0x00
    unsigned int nSize;             // 0x08

    Index_140947540 Add();   // 0x000000014093F9D0
    Entry_140947540& Back() { return pData[nSize - 1]; }
};

// Appends a snapshot of the source's state; returns false when the array could not grow.
// 0x0000000140947540
bool sub_0000000140947540(Source_140947540* pSource, Array_140947540* pArray)
{
    if (pArray->Add().nIndex == g_0000000141D38140)
        return false;
    Entry_140947540& tEntry = pArray->Back();
    tEntry.pSource = pSource;
    tEntry.nC = pSource->nC;
    tEntry.tE = pSource->tE;
    tEntry.tF = pSource->tF;
    tEntry.vA = Vec4_140947540(pSource->vA);
    tEntry.vB = Vec4_140947540(pSource->vB);
    tEntry.nD = pSource->nD;
    tEntry.nG = pSource->nG;
    tEntry.nH = pSource->nH;
    return true;
}

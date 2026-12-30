// iblis: std:c++17
#include <new>

// Arguments 0 and 7 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408697B0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408697B0

// The state's constructor, compiled along in this unit's own namespace, so that the registers it leaves alone are known here.
namespace
{
// non-original physical initialization view of observed packed scalar words. Each word is actual written storage; untouched gaps remain untouched. 0x3f800000 is the IEEE754 pair {1.f,0.f}, not code bytes. No padding is written or used.
#pragma pack(push,4)
// non-original scalar value boundary, carrying only the actual64 bits; ordinary assignments do not create observable accesses or added fields.
struct Word_887050{unsigned long long bits;Word_887050(){}Word_887050&operator=(unsigned long long value){bits=value;return *this;}};

struct State_140815CB0{
 float x,y,z,unitW,trailingZero;Word_887050 zero14[11];
 Word_887050 unit6C;Word_887050 zero74[11];Word_887050 unitCC;Word_887050 zeroD4[10];
 Word_887050 unit124,zero12C;unsigned int zero134;Word_887050 unit138;char untouched140[4];
 Word_887050 zero144[2];unsigned int zero154;Word_887050 unit158;Word_887050 zero160[5];unsigned int zero188;char untouched18C[4];
 Word_887050 zero190[4];char untouched1B0[16];Word_887050 tag1C0;State_140815CB0();
};
#pragma pack(pop)
static_assert(sizeof(State_140815CB0)==0x1c8,"minimal observed initialization view");
// non-original: the observed leading IEEE754 coefficients use actual float-value assignments; their five32-bit stores may merge into the observed scalar word stores. No padding or untouched bytes are cleared.
// Non-original scalar value assignments preserve actual fields without declaring volatile storage. All initialized members are written exactly once; ordinary constructor lifetimes begin before these writes.
// 0x0000000140815CB0
__declspec(noinline) State_140815CB0::State_140815CB0(){x=0.f;y=0.f;z=0.f;unitW=1.f;trailingZero=0.f;auto p=this;
p->zero14[0]=0;p->zero14[1]=0;p->zero14[2]=0;p->zero14[3]=0;p->zero14[4]=0;p->zero14[5]=0;p->zero14[6]=0;p->zero14[7]=0;p->zero14[8]=0;p->zero14[9]=0;p->zero14[10]=0;
p->zero74[0]=0;p->zero74[1]=0;p->zero74[2]=0;p->zero74[3]=0;p->zero74[4]=0;p->zero74[5]=0;p->zero74[6]=0;p->zero74[7]=0;p->zero74[8]=0;p->zero74[9]=0;p->zero74[10]=0;
p->zeroD4[0]=0;p->zeroD4[1]=0;p->zeroD4[2]=0;p->zeroD4[3]=0;p->zeroD4[4]=0;p->zeroD4[5]=0;p->zeroD4[6]=0;p->zeroD4[7]=0;p->zeroD4[8]=0;p->zeroD4[9]=0;
p->zero12C=0;p->zero134=0;p->zero144[0]=0;p->zero144[1]=0;p->zero154=0;
p->zero160[0]=0;p->zero160[1]=0;p->zero160[2]=0;p->zero160[3]=0;p->zero160[4]=0;
p->zero188=0;p->zero190[0]=0;p->zero190[1]=0;p->zero190[2]=0;p->zero190[3]=0;
p->unit6C=0x3f800000ULL;p->unitCC=0x3f800000ULL;p->unit124=0x3f800000ULL;p->unit138=0x3f800000ULL;p->unit158=0x3f800000ULL;p->tag1C0=1;}
}


struct Scratch_1408F3E40
{
    void* aData[sizeof(State_140815CB0) / 8];   // pointers (non-original): no buffer check, as in the original

    float& Alpha() { return *(float*)((char*)aData + 0x138); }
};

// A number that may be missing.
struct MaybeMask_1408F3E40
{
    unsigned int nValue;                    // 0x00
    char a04[4];
    bool bSet;                              // 0x08

    unsigned int GetOr(unsigned int nOther) const { return bSet ? nValue : nOther; }
};
struct Options_1408F3E40
{
    char a000[0x170];
    MaybeMask_1408F3E40 tFirst;             // 0x170
    char a17C[0x3E0 - 0x17C];
    MaybeMask_1408F3E40 tSecond;            // 0x3E0
};
struct Fade_1408F3E40
{
    float fA, fB;                           // 0x00
};
struct Model_1408F3E40
{
    char a00[0x20];
    unsigned int nMask;                     // 0x20
    unsigned short nBits : 4;               // 0x24
    unsigned short bOpaque : 1;
};
struct Item_1408F3E40
{
    void* p00;                              // 0x00
    const Fade_1408F3E40* pFade;            // 0x08
    const Model_1408F3E40* pModel;          // 0x10
    void* pPlace;                           // 0x18
    int nEntity;                            // 0x20
};
template <class T> inline const T& Lesser(const T& a, const T& b) { return b < a ? b : a; }

// Draws an item once for each of the two passes whose mask it is in.
struct Draw_1408F3E40
{
    const Options_1408F3E40* pOptions;      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void** pp18;                            // 0x18
    void* p20;                              // 0x20
    void* pFirst;                           // 0x28
    void* pSecond;                          // 0x30

    void sub_00000001408F3E40(const Item_1408F3E40& tItem) const;   // 0x00000001408F3E40
};

// 0x00000001408F3E40
void Draw_1408F3E40::sub_00000001408F3E40(const Item_1408F3E40& tItem) const
{
    const Fade_1408F3E40& tFade = *tItem.pFade;
    const Model_1408F3E40& tModel = *tItem.pModel;
    void* const pPlace = tItem.pPlace;
    const int nEntity = tItem.nEntity;
    Scratch_1408F3E40 tScratch;
    new (&tScratch) State_140815CB0;
    tScratch.Alpha() = static_cast<unsigned char>(tModel.bOpaque) ? 1.0f : Lesser(tFade.fB, tFade.fA);
    if (pOptions->tFirst.GetOr(0) & tModel.nMask)
        sub_00000001408697B0(nullptr, p10, *pp18, nEntity, pPlace, (void*)&tModel, &tScratch, nullptr, p20, pFirst, 1);
    if (pOptions->tSecond.GetOr(0) & tModel.nMask)
        sub_00000001408697B0(nullptr, p10, *pp18, nEntity, pPlace, (void*)&tModel, &tScratch, nullptr, p20, pSecond, 1);
}

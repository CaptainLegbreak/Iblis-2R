#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Texture_140865610;
// A counted graphics resource.
struct Resource_140865610
{
    long nReferences;                       // 0x00
    std::atomic<unsigned char> nKind;       // 0x04
    char a05[0x3];
    Texture_140865610* pTexture;            // 0x08
};
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70
struct Handle_140865610
{
    Resource_140865610* p;                  // 0x00

    Handle_140865610(const Handle_140865610& o) : p(o.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nReferences, 1);
    }
    ~Handle_140865610()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
    bool IsValid() const { return p && p->nKind != 4; }
};
extern Handle_140865610 g_0000000141D5CC40;   // 0x0000000141D5CC40
inline Handle_140865610 NoHandle() { return g_0000000141D5CC40; }
inline bool operator!=(const Handle_140865610& a, const Handle_140865610& b) { return a.p != b.p; }

struct Extent_140865610
{
    int nWidth, nHeight, nDepth;            // 0x00
};
struct Offset_140865610
{
    int x, y, z;                            // 0x00

    Offset_140865610() : x(0), y(0), z(0) {}
};
struct Layer_140865610
{
    unsigned int nMip;                      // 0x00
    unsigned int nLayer;                    // 0x04
    Offset_140865610 tOffset;               // 0x08

    Layer_140865610() {}
};
struct Copy_140865610
{
    Layer_140865610 tFrom;                  // 0x00
    Layer_140865610 tTo;                    // 0x14
    Extent_140865610 tExtent;               // 0x28
};
// The way a texture is about to be used.
struct Barrier_140865610
{
    unsigned char nType;                    // 0x00
    unsigned int nState;                    // 0x04
    unsigned char nPlanes, n09;             // 0x08
    bool b0A;                               // 0x0A
    int n0C, n10;                           // 0x0C
    int n14, n18;                           // 0x14
    int n1C, n20, n24;                      // 0x1C
    bool b28;                               // 0x28
    int a2C[4];                             // 0x2C
    bool b3C, b3D, b3E;                     // 0x3C

    Barrier_140865610(unsigned char t, unsigned int s) : nType(t), nState(s), nPlanes(0x1F), n09(0), b0A(false), n14(0), n18(0), n1C(1), n20(1), n24(1), b28(false), a2C{}, b3C(false), b3D(false), b3E(false) {}
};
struct Commands_140865610
{
    virtual void V00(); virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20();
    virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48();
    virtual void SetUse(Texture_140865610* pTexture, const Barrier_140865610& tUse);   // +0x50
    virtual void V58(); virtual void V60();
    virtual void Copy(Texture_140865610* pTo, Texture_140865610* pFrom, const Copy_140865610& tCopy);   // +0x68
};
struct Context_140865610
{
    char a00[0x10];
    Commands_140865610* pCommands;          // 0x10
};
struct Owner_140865610
{
    char a00[0x10];
    Context_140865610* pContext;            // 0x10
};
struct ListBody_140865610
{
    char a00[0x20];
    Commands_140865610 tCommands;           // 0x20
};
struct List_140865610
{
    void* p00;                              // 0x00
    ListBody_140865610* pBody;              // 0x08
};
struct Source_140865610
{
    char a00[0x48];
    Texture_140865610* pTexture;            // 0x48
};
// Copies one layer of a source into a texture, when there is a texture.
struct CopyLayer_140865610
{
    Owner_140865610* pOwner;                // 0x00
    List_140865610*& pList;                 // 0x08

    void sub_0000000140865610(unsigned int nLayer, const Extent_140865610& tExtent, const Handle_140865610& tTo, Source_140865610* pFrom, unsigned int nMip) const;   // 0x0000000140865610
};

// 0x0000000140865610
void CopyLayer_140865610::sub_0000000140865610(unsigned int nLayer, const Extent_140865610& tExtent, const Handle_140865610& tTo, Source_140865610* pFrom, unsigned int nMip) const
{
    if (tTo.IsValid() && tTo != NoHandle() && nMip != 0xFFFF)
    {
        pOwner->pContext->pCommands->SetUse(tTo.p->pTexture, Barrier_140865610(2, 9));
        Copy_140865610 tCopy;
        tCopy.tFrom.nMip = 0;
        tCopy.tFrom.nLayer = nLayer;
        tCopy.tFrom.tOffset = Offset_140865610();
        tCopy.tExtent = tExtent;
        tCopy.tTo.nMip = nMip;
        tCopy.tTo.nLayer = nLayer;
        tCopy.tTo.tOffset = Offset_140865610();
        pList->pBody->tCommands.Copy(tTo.p->pTexture, pFrom->pTexture, tCopy);
    }
}

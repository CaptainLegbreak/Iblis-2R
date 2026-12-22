#include <emmintrin.h>
#pragma pack(push, 4)
struct FormatQuery_140980450
{
    unsigned char nKind = 2;                // 0x00
    unsigned int nFormat = 9;               // 0x04
    unsigned char nUsage = 0x1F;            // 0x08
    unsigned char n09 = 0;                  // 0x09
    unsigned char b0A = 0;                  // 0x0A
    unsigned char b0B;                      // 0x0B
    unsigned int n0C;                       // 0x0C
    unsigned int n10;                       // 0x10
    unsigned long long n14 = 0;             // 0x14
    unsigned int n1C = 1;                   // 0x1C
    unsigned int nMaxLevels = 1;            // 0x20
    unsigned int n24 = 1;                   // 0x24
    unsigned char b28 = 0;                  // 0x28
    unsigned char a29[3];
    unsigned char a2C[16] = {};             // 0x2C
    unsigned short n3C = 0;                 // 0x3C
    unsigned char b3E = 0;                  // 0x3E
};
#pragma pack(pop)

struct Device_140980450
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void QueryFormat(unsigned long long hResource, FormatQuery_140980450* pQuery);   // slot 10
};

#pragma pack(push, 4)
struct ViewDesc_140980450
{
    unsigned long long hResource;           // 0x00
    unsigned char nType;                    // 0x08
    unsigned char nSubType;                 // 0x09
    struct Range
    {
        unsigned int n0C;                   // 0x0C
        unsigned int n10;                   // 0x10
        unsigned int nLevel;                // 0x14
        unsigned int nLevels;               // 0x18
    } tRange = {};
    unsigned short n1C = 0;                 // 0x1C
};
#pragma pack(pop)

struct View_140980860
{
    unsigned long long a[2];
    unsigned long long n10;
    char aTail[0x10];
    View_140980860() : n10(0) { a[0] = 0; a[1] = 0; }
    void Create(Device_140980450* pDevice, const ViewDesc_140980450* pDesc, int nFlags);   // 0x0000000140980860
};

struct ViewList_140980A30
{
    void PushBack(View_140980860* pView);   // 0x0000000140980A30
};

struct Texture_140980450
{
    unsigned long long hResource;           // 0x00
    char unk0x08[0x48 - 0x08];
    ViewList_140980A30 tViews;              // 0x48
};

// Makes one view per mip level of the texture, up to the given count and the levels its format allows (6 for a
// cube), and adds each to the texture's list.
// 0x0000000140980450
Texture_140980450* sub_0000000140980450(Texture_140980450* pThis, Device_140980450* pDevice, int nFlags, void* pUnused, unsigned int nCount)
{
    FormatQuery_140980450 tQuery;
    pDevice->QueryFormat(pThis->hResource, &tQuery);
    unsigned int nLevels;
    if (tQuery.nKind == 6)
        nLevels = nCount > 6 ? 6 : nCount;
    else
        nLevels = tQuery.nMaxLevels < nCount ? tQuery.nMaxLevels : nCount;
    for (unsigned int i = 0; i < nLevels; ++i)
    {
        View_140980860 tView;
        ViewDesc_140980450 tDesc;
        tDesc.hResource = pThis->hResource;
        tDesc.nType = 9;
        tDesc.nSubType = 0x88;
        tDesc.tRange.nLevel = i;
        tDesc.tRange.nLevels = 1;
        tView.Create(pDevice, &tDesc, nFlags);
        pThis->tViews.PushBack(&tView);
    }
    return pThis;
}

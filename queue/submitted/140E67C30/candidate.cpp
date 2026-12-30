// iblis: std:c++17
struct KindInfo
{
    int nFlag;                              // 0x00
    int n04;                                // 0x04
    int nBytes;                             // 0x08
    char a0C[20];
};
extern const KindInfo g_00000001415793BC[];   // 0x00000001415793BC

// The number of a class.
struct TypeId_140E67C30
{
    int n;                                  // 0x00
};
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Targets_140E67C30;
struct Described_140E67C30
{
    virtual void V00();
    virtual void GetType(TypeId_140E67C30& tType) const;   // +0x08
};
struct Stream_140E67C30
{
    int nKind;                              // 0x00
    unsigned int nStream;                   // 0x04
    unsigned int n08;                       // 0x08
};
struct Layout_140E67C30
{
    char a00[8];
    Described_140E67C30* pTargets;          // 0x08
    char a10[0x10];
    Stream_140E67C30* pStreams;             // 0x20
};
struct Section_140E67C30
{
    Layout_140E67C30* pLayout;              // 0x00
};
struct Range_140E67C30
{
    Section_140E67C30* pSection;            // 0x00
};
struct Out_140E67C30
{
    unsigned int nStream;                   // 0x00
    unsigned char* pData;                   // 0x08
    unsigned int nCount;                    // 0x10
};
struct Outs_140E68BA0;
struct Builder_140E68BA0 { void sub_0000000140E68BA0(Outs_140E68BA0& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E68BA0
struct Outs_140E68EE0;
struct Builder_140E68EE0 { void sub_0000000140E68EE0(Outs_140E68EE0& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E68EE0
struct Outs_140E69260;
struct Builder_140E69260 { void sub_0000000140E69260(Outs_140E69260& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E69260
struct Outs_140E695A0;
struct Builder_140E695A0 { void sub_0000000140E695A0(Outs_140E695A0& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E695A0
struct Outs_140E69960;
struct Builder_140E69960 { void sub_0000000140E69960(Outs_140E69960& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E69960
struct Outs_140E69CA0;
struct Builder_140E69CA0 { void sub_0000000140E69CA0(Outs_140E69CA0& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E69CA0
struct Outs_140E6A070;
struct Builder_140E6A070 { void sub_0000000140E6A070(Outs_140E6A070& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E6A070
struct Outs_140E6A3B0;
struct Builder_140E6A3B0 { void sub_0000000140E6A3B0(Outs_140E6A3B0& tOuts, unsigned int nOut, unsigned int nStream); };   // 0x0000000140E6A3B0

// The buffers that the streams of a section go to.
struct Outs_140E67C30
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    bool bWhole;                            // 0x10

    const Out_140E67C30& operator[](unsigned int n) const { return *(const Out_140E67C30*)(pData + n * nStride); }
    void sub_0000000140E67C30(const Range_140E67C30& tRange);   // 0x0000000140E67C30
};
// What the routines work with.
struct Builder_140E67C30
{
    const Range_140E67C30* pRange;          // 0x00
    Section_140E67C30* pSection;            // 0x08
    Targets_140E67C30* pTargets;            // 0x10
};
// Fills each buffer from its stream, by the routine for the size of the stream's elements.
// 0x0000000140E67C30
void Outs_140E67C30::sub_0000000140E67C30(const Range_140E67C30& tRange)
{
    Section_140E67C30* const pSection = tRange.pSection;
    if (!pSection)
        return;
    const Layout_140E67C30* const pLayout = pSection->pLayout;
    TypeId_140E67C30 tType;
    pLayout->pTargets->GetType(tType);
    if (*(const int*)&g_0000000141DCC0C4 != tType.n)
        return;
    Targets_140E67C30* const pTargets = (Targets_140E67C30*)pLayout->pTargets;
    if (!pTargets)
        return;
    const unsigned int nOuts = nCount;
    Builder_140E67C30 tBuilder = { &tRange, pSection, pTargets };
    for (unsigned int i = 0; i < nOuts; ++i)
    {
        if ((*this)[i].nCount == 0)
            continue;
        const unsigned int nStream = (*this)[i].nStream;
        switch (g_00000001415793BC[pSection->pLayout->pStreams[nStream].nKind].nBytes)
        {
        case 4:
            if (bWhole)
                ((Builder_140E68BA0&)tBuilder).sub_0000000140E68BA0((Outs_140E68BA0&)*this, i, nStream);
            else
                ((Builder_140E68EE0&)tBuilder).sub_0000000140E68EE0((Outs_140E68EE0&)*this, i, nStream);
            break;
        case 8:
            if (bWhole)
                ((Builder_140E69260&)tBuilder).sub_0000000140E69260((Outs_140E69260&)*this, i, nStream);
            else
                ((Builder_140E695A0&)tBuilder).sub_0000000140E695A0((Outs_140E695A0&)*this, i, nStream);
            break;
        case 12:
            if (bWhole)
                ((Builder_140E69960&)tBuilder).sub_0000000140E69960((Outs_140E69960&)*this, i, nStream);
            else
                ((Builder_140E69CA0&)tBuilder).sub_0000000140E69CA0((Outs_140E69CA0&)*this, i, nStream);
            break;
        case 16:
            if (bWhole)
                ((Builder_140E6A070&)tBuilder).sub_0000000140E6A070((Outs_140E6A070&)*this, i, nStream);
            else
                ((Builder_140E6A3B0&)tBuilder).sub_0000000140E6A3B0((Outs_140E6A3B0&)*this, i, nStream);
            break;
        }
    }
}

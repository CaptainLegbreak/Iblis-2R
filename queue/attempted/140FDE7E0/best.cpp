#include <iso646.h>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
SharedRef_00000001405A5060* sub_0000000140773C90(SharedRef_00000001405A5060* pOut, const char* pFormat, ...);   // 0x0000000140773C90

// The number of a name, or the number that stands for none.
struct Index_141009D00
{
    int nValue;                             // 0x00

    Index_141009D00() {}
    Index_141009D00(int nIndex) : nValue(nIndex) {}
};
struct Name_141009D00
{
    Shared_00000001405A5060* pText;         // 0x00
};
Index_141009D00 sub_0000000141009D00(const Name_141009D00* pName);   // 0x0000000141009D00
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct sub_00000001405ABDB0
{
    int nValue;                             // 0x00

    sub_00000001405ABDB0();   // 0x00000001405ABDB0
};
extern sub_00000001405ABDB0 g_0000000141DCC7A0[16];   // 0x0000000141DCC7A0

struct Text_140FDE7E0 : SharedRef_00000001405A5060
{
    __forceinline ~Text_140FDE7E0()
    {
        Shared_00000001405A5060* const p = pShared;
        if (p and _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};
// The number of the name of a color stream; the first sixteen are kept ready.
__forceinline int ColorName(const unsigned int nStream)
{
    if (nStream < 16)
        return g_0000000141DCC7A0[nStream].nValue;
    Text_140FDE7E0 tText;
    return sub_0000000141009D00((const Name_141009D00*)sub_0000000140773C90(&tText, "ColorStream%d", nStream)).nValue;
}

struct Index_0000000141047F50
{
    int nValue;                             // 0x00

    Index_0000000141047F50() {}
    Index_0000000141047F50(int nIndex) : nValue(nIndex) {}
};
struct Slots_0000000141047F50
{
    int nCount;                             // 0x00
    char a04[4];
    union
    {
        const unsigned int* pHeap;          // 0x08
        char aInline[0x28];                 // 0x08
    };
    unsigned int nStride;                   // 0x30
    unsigned int nPackedMask;               // 0x34

    __forceinline const unsigned int* Data() const
    {
        return nCount < 0 ? pHeap : (const unsigned int*)(((unsigned long long)aInline + 3) & ~3ull);
    }
    Index_0000000141047F50 sub_0000000141047F50(unsigned int nSlot);   // 0x0000000141047F50
};
struct Stream_14104B850
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Stream_14104B850() : pData(nullptr), nCount(0), nStride(0) {}
    __forceinline Stream_14104B850(const char* p, const unsigned int n, const unsigned int s) : pData(p), nCount(n), nStride(s) {}
};
struct Buffer_140FDE7E0
{
    unsigned long long nData;               // 0x00
    Slots_0000000141047F50 tSlots;          // 0x08
};
struct Mesh_140FDE7E0
{
    char a00[0x10];
    Buffer_140FDE7E0 tVertices;             // 0x10
    const char* pIndices;                   // 0x50
    unsigned int nIndices;                  // 0x58
    char a5C[4];
    unsigned int nTopology : 2;             // 0x60
    unsigned int nShort : 1;
};
Stream_14104B850 sub_0000000140FDFC50(const Buffer_140FDE7E0& tBuffer, unsigned int nEntry);   // 0x0000000140FDFC50
Stream_14104B850 sub_0000000140FDFBB0(const Buffer_140FDE7E0& tBuffer, unsigned int nEntry);   // 0x0000000140FDFBB0
struct Output_14104B850;
void sub_000000014104B850(Output_14104B850* pOutput, unsigned int nTopology, unsigned int nIndexSize, unsigned int nIndices, const char* pIndices, const Stream_14104B850& tPositions, const Stream_14104B850& tColors);   // 0x000000014104B850

__forceinline void* operator new(unsigned long long, void* p) { return p; }
typedef Stream_14104B850* Fill_140FDE7E0(Stream_14104B850* pOut, const Buffer_140FDE7E0& tBuffer, unsigned int nEntry);
#define Out ((Fill_140FDE7E0*)sub_0000000140FDFC50)
#define NAME ColorName(nStream)
// Hands the triangles of a mesh on with their positions and, when the mesh has the stream, one channel of a color stream.
// 0x0000000140FDE7E0
void sub_0000000140FDE7E0(Mesh_140FDE7E0* pMesh, unsigned int nStream, unsigned int nChannel, Output_14104B850* pOutput)
{
    Stream_14104B850 tColors;
    if (nStream != g_0000000141C48F60)
    {
        const unsigned int tName = NAME;
        const Index_0000000141047F50 tEntry = pMesh->tVertices.tSlots.sub_0000000141047F50(tName);
        if (tEntry.nValue != g_0000000141C48F60 and (pMesh->tVertices.tSlots.Data()[(unsigned int)tEntry.nValue] & 0x1F) == 0x1F)
        {
            Out(&tColors, pMesh->tVertices, tEntry.nValue);
            tColors = Stream_14104B850(tColors.pData + (nChannel < 3 ? nChannel : 3) * 4ull, tColors.nCount, tColors.nStride);
        }
    }
    const Stream_14104B850 tPositions = (((const unsigned char*)pMesh)[0x4C] & 2) and g_0000000141C48F60 != 0 ? sub_0000000140FDFBB0(pMesh->tVertices, 0) : Stream_14104B850();
    sub_000000014104B850(pOutput, pMesh->nTopology, pMesh->nShort ? 2 : 4, pMesh->nIndices, pMesh->pIndices, tPositions, tColors);
}

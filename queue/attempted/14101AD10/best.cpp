// Scatters one vertex attribute from a packed source into several streams: for each target (stream, first vertex,
// vertex count) whose stream has the attribute, the attribute's slice is filled with the source's single value
// (source stride 0), copied from the source's next vertices (same stride), or cleared (stride mismatch).
#include <string.h>

void sub_0000000140805ED0(void* pData, const void* pValue, unsigned int nCount, unsigned int nSize);   // 0x0000000140805ED0

struct Attribute_14101AD10
{
    char* pData;                            // 0x00
    char _unk0x08[4];
    unsigned int nStride;                   // 0x0C
    char _unk0x10[8];
};

struct Stream_14101AD10
{
    char _unk0x00[0x28];
    Attribute_14101AD10* pAttributes;       // 0x28
};

struct Target_14101AD10
{
    Stream_14101AD10* pStream;              // 0x00
    unsigned int nFirst;                    // 0x08
    unsigned int nCount;                    // 0x0C
};

struct Targets_14101AD10
{
    Target_14101AD10* pData;                // 0x00
    unsigned int nCount;                    // 0x08

    const Target_14101AD10* begin() const { return pData; }
    const Target_14101AD10* end() const { return pData + nCount; }
};

struct Source_14101AD10
{
    char* pData;                            // 0x00
    char _unk0x08[4];
    unsigned int nStride;                   // 0x0C

    void sub_000000014101AD10(const Targets_14101AD10* pTargets, unsigned int nAttribute);
};

// 0x000000014101AD10
void Source_14101AD10::sub_000000014101AD10(const Targets_14101AD10* pTargets, unsigned int nAttribute)
{
    unsigned int nOffset = 0;
    for (const Target_14101AD10& tTarget : *pTargets)
    {
        const Target_14101AD10* pTarget = &tTarget;
        unsigned int nCount = pTarget->nCount;
        const Attribute_14101AD10& tAttr = pTarget->pStream->pAttributes[nAttribute];
        if (tAttr.pData)
        {
            unsigned int nSize = tAttr.nStride;
            char* pDest = tAttr.pData + nSize * pTarget->nFirst;
            if (!nStride)
                sub_0000000140805ED0(pDest, pData, nCount, nSize);
            else if (nStride == nSize)
                memcpy(pDest, pData + nStride * nOffset, nSize * nCount);
            else
                memset(pDest, 0, nSize * nCount);
        }
        nOffset += nCount;
    }
}

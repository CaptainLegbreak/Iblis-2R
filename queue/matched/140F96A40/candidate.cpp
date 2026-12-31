// Scatters one vertex attribute from a packed source into several streams: for each target (stream, first vertex,
// vertex count) whose stream has the attribute, the attribute's slice is filled with the source's single value
// (source stride 0), copied from the source's next vertices (same stride), or cleared (stride mismatch).
#include <string.h>

void sub_0000000140794DB0(void* pData, const void* pValue, unsigned int nCount, unsigned int nSize);   // 0x0000000140794DB0

// The array's iterator: a pointer in a class of its own, as the original's container has it.
template <class T>
struct ArrayIterator
{
    T* p;
    ArrayIterator(T* pItem) : p(pItem) {}
    T& operator*() const { return *p; }
    ArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator& tOther) const { return p != tOther.p; }
};
struct Attribute_140F96A40
{
    char* pData;                            // 0x00
    char _unk0x08[4];
    unsigned int nStride;                   // 0x0C
    char _unk0x10[8];
};

struct Stream_140F96A40
{
    char _unk0x00[0x28];
    Attribute_140F96A40* pAttributes;       // 0x28
};

struct Target_140F96A40
{
    Stream_140F96A40* pStream;              // 0x00
    unsigned int nFirst;                    // 0x08
    unsigned int nCount;                    // 0x0C
};

struct Targets_140F96A40
{
    Target_140F96A40* pData;                // 0x00
    unsigned int nCount;                    // 0x08

    ArrayIterator<const Target_140F96A40> begin() const { return pData; }
    ArrayIterator<const Target_140F96A40> end() const { return pData + nCount; }
};

struct Source_140F96A40
{
    char* pData;                            // 0x00
    char _unk0x08[4];
    unsigned int nStride;                   // 0x0C

    void sub_0000000140F96A40(const Targets_140F96A40* pTargets, unsigned int nAttribute);
};

// 0x0000000140F96A40
void Source_140F96A40::sub_0000000140F96A40(const Targets_140F96A40* pTargets, unsigned int nAttribute)
{
    unsigned int nOffset = 0;
    for (const Target_140F96A40& tTarget : *pTargets)
    {
        const Target_140F96A40* pTarget = &tTarget;
        const unsigned int nTotal = pTarget->nCount;
        const unsigned int& nCount = nTotal;
        const Attribute_140F96A40& tAttr = pTarget->pStream->pAttributes[nAttribute];
        if (tAttr.pData)
        {
            unsigned int nSize = tAttr.nStride;
            char* pDest = tAttr.pData + nSize * pTarget->nFirst;
            if (!nStride)
                sub_0000000140794DB0(pDest, pData, nCount, nSize);
            else if (nSize == nStride)
                memcpy(pDest, pData + nStride * nOffset, nSize * nCount);
            else
                memset(pDest, 0, nSize * nCount);
        }
        nOffset += nCount;
    }
}

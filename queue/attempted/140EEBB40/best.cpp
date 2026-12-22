#include <string.h>

struct IndexSource_140EEBB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Write16(unsigned short* pOut, unsigned int nCount, unsigned short nBase);
    virtual void Write32(unsigned int* pOut, unsigned int nCount, unsigned int nBase);
    unsigned int nUnk08;            // 0x08
    unsigned int nVertexStep;       // 0x0C
    unsigned int nIndexStep;        // 0x10
};

struct Mesh_140EEBB40
{
    char aPad00[8];
    IndexSource_140EEBB40* pSource; // 0x08
    char aPad10[0x0C];
    unsigned int nBaseVertex;       // 0x1C
    unsigned int nBaseIndex;        // 0x20
};

struct Request_140EEBB40
{
    Mesh_140EEBB40* pMesh;          // 0x00
    char aPad08[4];
    unsigned int nVertexOffset;     // 0x0C
    unsigned int nIndexOffset;      // 0x10
    char aPad14[8];
    unsigned int nMaxCount;         // 0x1C
};

struct IndexBuffer_140EEBB40
{
    char aPad00[0x10];
    void* pData;                    // 0x10
    unsigned int nIndexCapacity;    // 0x18
    unsigned int nVertexCapacity;   // 0x1C
    bool bWide;                     // 0x20
};

// Fills the request's slice of the index buffer from its mesh's index source, as many whole groups as both
// buffers hold, and zeroes the groups that did not fit.
// 0x0000000140EEBB40
void sub_0000000140EEBB40(IndexBuffer_140EEBB40* pThis, Request_140EEBB40* pRequest)
{
    void* pData = pThis->pData;
    Mesh_140EEBB40* pMesh = pRequest->pMesh;
    if (!pData || !pThis->nIndexCapacity)
        return;
    unsigned int nStart = pMesh->nBaseIndex + pRequest->nIndexOffset;
    if (nStart >= pThis->nIndexCapacity)
        return;
    IndexSource_140EEBB40* pSource = pMesh->pSource;
    unsigned int nStep = pSource->nIndexStep;
    unsigned int nCount = (pThis->nIndexCapacity - pMesh->nBaseIndex - pRequest->nIndexOffset) / nStep;
    if (nCount >= pRequest->nMaxCount)
        nCount = pRequest->nMaxCount;
    unsigned int nFirstVertex = pMesh->nBaseVertex + pRequest->nVertexOffset;
    unsigned int nWritten;
    if (nFirstVertex < pThis->nVertexCapacity)
    {
        unsigned int nFit = (pThis->nVertexCapacity - pMesh->nBaseVertex - pRequest->nVertexOffset) / pSource->nVertexStep;
        nWritten = nCount;
        if (nFit < nCount)
            nWritten = nFit;
    }
    else
        nWritten = 0;
    if (pThis->bWide)
    {
        pSource->Write32(static_cast<unsigned int*>(pData) + nStart, nWritten, nFirstVertex);
        if (nWritten < nCount)
            memset(static_cast<unsigned int*>(pThis->pData) + (pRequest->pMesh->nBaseIndex + pRequest->nIndexOffset), 0, static_cast<unsigned long long>(nCount - nWritten) * nStep * 4);
    }
    else
    {
        pSource->Write16(static_cast<unsigned short*>(pData) + nStart, nWritten, static_cast<unsigned short>(pMesh->nBaseVertex + pRequest->nVertexOffset));
        if (nWritten < nCount)
            memset(static_cast<unsigned short*>(pThis->pData) + (pRequest->pMesh->nBaseIndex + pRequest->nIndexOffset), 0, static_cast<unsigned long long>(nCount - nWritten) * nStep * 2);
    }
}

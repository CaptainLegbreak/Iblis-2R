// Builds an object's second index buffer: for triangles, room for the triangle and the edge entries (each rounded up
// to an even count), else one per index; the buffer comes from the caller or is allocated (and owned); the source
// indices are first expanded by the layout's helper, then copied across by 0x140EDF770 and handed on.

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the alloc hook is called (0x1407E3940 does the same)

struct Span_140EDEBC0
{
    unsigned long long* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Mesh_140EDEBC0;
void sub_0000000140F19220(Mesh_140EDEBC0* pMesh, int nFirst, unsigned int nCount, Span_140EDEBC0* pOut);   // 0x0000000140F19220
void sub_0000000140F195A0(Mesh_140EDEBC0* pMesh, int nFirst, unsigned int nCount, Span_140EDEBC0* pOut);   // 0x0000000140F195A0
void sub_0000000140F19910(Mesh_140EDEBC0* pMesh, int nFirst, unsigned int nCount, Span_140EDEBC0* pOut);   // 0x0000000140F19910
void sub_0000000140F19BE0(Mesh_140EDEBC0* pMesh, int nFirst, unsigned int nCount, Span_140EDEBC0* pOut);   // 0x0000000140F19BE0
void sub_0000000140EDF770(unsigned long long* pBegin, unsigned long long* pEnd, unsigned long long* pOut);   // 0x0000000140EDF770
void sub_0000000140F184D0(Mesh_140EDEBC0* pMesh, const Span_140EDEBC0* pSpan);   // 0x0000000140F184D0
void sub_0000000140932D10(Mesh_140EDEBC0* pMesh);   // 0x0000000140932D10
// iblis: differs record type spelled by this unit

struct Mesh_140EDEBC0
{
    char pad00[0x28];
    unsigned int nVertices;                 // 0x28
    int n2C;                                // 0x2C
    int nIndexFormat;                       // 0x30
    char pad34[0x70 - 0x34];
    void* pIndices;                         // 0x70
    unsigned int nIndexCount;               // 0x78
    char pad7C[0x80 - 0x7C];
    unsigned int nCount;                    // 0x80
    int nPrimitive;                         // 0x84
    char pad88[0xE8 - 0x88];
    unsigned long long* pBuffer;            // 0xE8
    bool bOwnsBuffer;                       // 0xF0
};

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// 0x0000000140EDEBC0
void sub_0000000140EDEBC0(Mesh_140EDEBC0* pMesh, unsigned long long* pBuffer)
{
    const unsigned int nCount = pMesh->nCount;
    if (!nCount)
        return;
    unsigned int nRoom;
    if (pMesh->nPrimitive == 3)
        nRoom = ((pMesh->nVertices / 3 + 1) & ~1u) + ((pMesh->nVertices / 2 + 1) & ~1u);
    else
        nRoom = (nCount + 1) & ~1u;
    if (!pBuffer)
    {
        pMesh->bOwnsBuffer = true;
        const unsigned long long nBytes = (unsigned long long)(nRoom * 2) * 8;
        if (nBytes)
        {
            if (g_0000000141DE7268)
                pBuffer = (unsigned long long*)g_0000000141DE7268(nBytes, 16, 0);
            else
                pBuffer = (unsigned long long*)sub_00000001407E2F70(nBytes, 16, 0);
        }
        pMesh->pBuffer = pBuffer;
        if (!pBuffer)
            return;
    }
    else
        pMesh->pBuffer = pBuffer;
    unsigned long long* pSecond = pBuffer + nRoom;
    Span_140EDEBC0 tSpan = { pBuffer, nCount };
    if (pMesh->pIndices && pMesh->nIndexCount)
    {
        if (pMesh->nPrimitive == 1)
        {
            if (pMesh->nIndexFormat == 1)
                sub_0000000140F19220(pMesh, 0, nCount, &tSpan);
            else if (pMesh->nIndexFormat == 2)
                sub_0000000140F195A0(pMesh, 0, nCount, &tSpan);
        }
        else if (pMesh->nPrimitive == 2)
        {
            if (pMesh->nIndexFormat == 1)
                sub_0000000140F19910(pMesh, 0, nCount, &tSpan);
            else if (pMesh->nIndexFormat == 2)
                sub_0000000140F19BE0(pMesh, 0, nCount, &tSpan);
        }
    }
    sub_0000000140EDF770(pBuffer, (unsigned long long*)((char*)pBuffer + nCount * 8), pSecond);
    tSpan.pData = pSecond;
    tSpan.nCount = nCount;
    sub_0000000140F184D0(pMesh, &tSpan);
    sub_0000000140932D10(pMesh);
}

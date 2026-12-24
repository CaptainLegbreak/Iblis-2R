// Points the object's two strided views at the source vertices (16-byte stride; the second view at offset 8),
// fills the index remap table when present, then adds a reference to the shared data.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Vertex_140EAE2C0
{
    char unk0x00[0x0C];
    unsigned int nSlot;                     // 0x0C
};

struct Source_140EAE2C0
{
    Vertex_140EAE2C0* pVertices;            // 0x00
    int nCount;                             // 0x08
};

template <class T>
struct StridedView_140EAE2C0
{
    T* pData;                               // 0x00
    int nCount;                             // 0x08
    int nStride;                            // 0x0C

    StridedView_140EAE2C0(T* p, int n, int nStrideBytes) : pData(p), nCount(n), nStride(nStrideBytes) {}
};

struct Position_140EAE2C0;
struct Normal_140EAE2C0;

struct Object_140EAE2C0
{
    volatile long* pRefCount;               // 0x00
    unsigned int nCount;                    // 0x08
    StridedView_140EAE2C0<Position_140EAE2C0>* pFirstView;   // 0x10
    StridedView_140EAE2C0<Normal_140EAE2C0>* pSecondView;    // 0x18
    int* pRemap;                            // 0x20
    int nRemap;                             // 0x28
    char unk0x2C[0x70 - 0x2C];
    int nScale;                             // 0x70
    int nBase;                              // 0x74

    void Bind(const Source_140EAE2C0* pSource);
};

// 0x0000000140EAE2C0
void Object_140EAE2C0::Bind(const Source_140EAE2C0* pSource)
{
    if (pFirstView)
        *pFirstView = StridedView_140EAE2C0<Position_140EAE2C0>((Position_140EAE2C0*)pSource->pVertices, pSource->nCount, 16);
    if (pSecondView)
    {
        *pSecondView = StridedView_140EAE2C0<Normal_140EAE2C0>((Normal_140EAE2C0*)((char*)pSource->pVertices + 8), pSource->nCount, 16);
        StridedView_140EAE2C0<Normal_140EAE2C0>* pView = pSecondView;
        if (pView && pRemap && nRemap)
        {
            for (unsigned int i = 0; i < nCount; ++i)
                pRemap[pSource->pVertices[i].nSlot] = (nBase + i) * nScale;
        }
    }
    if (pRefCount)
        _InterlockedIncrement(pRefCount);
}

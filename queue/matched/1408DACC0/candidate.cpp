struct ByteBuffer_14077C720;
bool sub_000000014077D890(ByteBuffer_14077C720* pThis, unsigned int nCapacity);   // 0x000000014077D890
struct Array_1408DCC70;
struct Delegate_1408DCC70;
Array_1408DCC70* sub_00000001408DCC70(Array_1408DCC70* pArray, const Delegate_1408DCC70* pDelegate);   // 0x00000001408DCC70

template <typename T>
struct Iterator_1408DACC0
{
    T* p;                                   // 0x00
    unsigned int nStride;                   // 0x08

    Iterator_1408DACC0(T* pAt, unsigned int nBytes) : p(pAt), nStride(nBytes) {}
    T* operator->() const { return p; }
    bool operator!=(const Iterator_1408DACC0& t) const { return p != t.p; }
    Iterator_1408DACC0& operator++() { p = (T*)((char*)p + nStride); return *this; }
};
template <typename T>
struct Stream_1408DACC0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    bool IsEmpty() const { return !pData || !nCount; }
    Iterator_1408DACC0<T> Begin() const { return Iterator_1408DACC0<T>(pData, nStride); }
    Iterator_1408DACC0<T> End() const { return Iterator_1408DACC0<T>((T*)((char*)pData + nCount * nStride), nStride); }
};

struct Tasks_1408D9F70;
struct Vector3_1408DACC0
{
    float x;
    float y;
    float z;
};
// Generates the indices of a batch; where they must be sorted for the view it needs scratch memory.
struct IndexJob_1408D9F70
{
    int nSortMode;                          // 0x00 (0 never, 1 always, below 0 as the batch says)
    Vector3_1408DACC0 vAxis;                      // 0x04
    Stream_1408DACC0<void> tOutput;               // 0x10
    char aUnknown20[0x150];

    bool IsSorted(const Tasks_1408D9F70& tTasks) const;
    unsigned int GetScratchSize(const Tasks_1408D9F70& tTasks) const;
};
bool sub_0000000140E5DDA0(IndexJob_1408D9F70* pJob, Tasks_1408D9F70* pTasks, void* pScratch, unsigned int nScratchSize);   // 0x0000000140E5DDA0

struct Task_1408DACC0
{
    void* pObject;                          // 0x00
    void (*pfnRun)(void*);                  // 0x08
};
// The jobs to run for a batch.
struct Tasks_1408D9F70
{
    char aList[0x89];                       // 0x000
    bool bSegments;                         // 0x089
    bool bSorted;                           // 0x08A
    char aUnknown8B[0x9D];
    unsigned int nParticles;                // 0x128
    char aUnknown12C[4];
    unsigned int nIndices;                  // 0x130

    void Add(void* pObject, void (*pfnRun)(void*))
    {
        Task_1408DACC0 tTask;
        tTask.pfnRun = pfnRun;
        tTask.pObject = pObject;
        sub_00000001408DCC70((Array_1408DCC70*)this, (const Delegate_1408DCC70*)&tTask);
    }
};
void sub_0000000140E5BE50(Tasks_1408D9F70* pTasks, void* pSync, bool bWait);   // 0x0000000140E5BE50

template <unsigned int N>
inline unsigned int Align(unsigned int n)
{
    return (n + (N - 1)) & ~(N - 1);
}
inline bool IndexJob_1408D9F70::IsSorted(const Tasks_1408D9F70& tTasks) const
{
    if (nSortMode >= 0)
        return nSortMode != 0;
    return tTasks.bSorted;
}
inline unsigned int IndexJob_1408D9F70::GetScratchSize(const Tasks_1408D9F70& tTasks) const
{
    if (IsSorted(tTasks))
    {
        if (tTasks.bSegments)
            return (Align<2>(tTasks.nIndices) + Align<2>(tTasks.nIndices / 3) * 4) * 4;
        return Align<2>(tTasks.nParticles) * 16;
    }
    return 0;
}

struct Matrix_1408DACC0
{
    float a[16];
};
// Writes positions, normals and tangents.
struct GeometryJob_1408DACC0
{
    Matrix_1408DACC0 tView;                       // 0x00
    char aUnknown40[8];
    Stream_1408DACC0<void> tPositions;            // 0x48
    Stream_1408DACC0<void> tNormals;              // 0x58
    Stream_1408DACC0<void> tTangents;             // 0x68

    static void Run(void* pJob);
    bool IsValid() const
    {
        return (!tPositions.IsEmpty() || !tNormals.IsEmpty() || !tTangents.IsEmpty()) &&
               (tNormals.IsEmpty() || tNormals.nCount == tPositions.nCount) &&
               (tTangents.IsEmpty() || tTangents.nCount == tPositions.nCount);
    }
};
void sub_0000000140E5D3F0(void* pJob);   // 0x0000000140E5D3F0
// Writes the texture coordinates.
struct TexcoordJob_1408DACC0
{
    char aUnknown00[8];
    Stream_1408DACC0<void> tFirst;                // 0x08
    Stream_1408DACC0<void> tSecond;               // 0x18
    Stream_1408DACC0<void> tAtlas;                // 0x28

    bool IsValid() const
    {
        if (tFirst.IsEmpty() && tSecond.IsEmpty() && tAtlas.IsEmpty())
            return false;
        if (!tFirst.IsEmpty())
            return (tSecond.IsEmpty() || tSecond.nCount == tFirst.nCount) &&
                   (tAtlas.IsEmpty() || tAtlas.nCount == tFirst.nCount);
        return tSecond.nCount == tAtlas.nCount;
    }
};
void sub_0000000140E5D920(void* pJob);   // 0x0000000140E5D920
// One additional field to write.
struct Field_1408DACC0
{
    char aUnknown00[0x10];
    unsigned int nCount;                    // 0x10
};
struct FieldJob_1408DACC0
{
    Stream_1408DACC0<Field_1408DACC0> tFields;          // 0x00

    bool IsValid() const
    {
        if (tFields.IsEmpty())
            return false;
        unsigned int nCount = 0;
        for (Iterator_1408DACC0<Field_1408DACC0> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount)
            {
                nCount = it->nCount;
                break;
            }
        }
        for (Iterator_1408DACC0<Field_1408DACC0> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount != nCount && it->nCount)
                return false;
        }
        return true;
    }
};
void sub_0000000140E5E8D0(void* pJob);   // 0x0000000140E5E8D0

// What a view of the batch has to generate.
struct ViewJobs_1408DACC0
{
    unsigned int nView;                     // 0x000
    IndexJob_1408D9F70 tIndices;                  // 0x008
    GeometryJob_1408DACC0 tGeometry;              // 0x178
};
struct ViewNeeds_1408DACC0
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnknown04;                // 0x04
};
struct View_1408DACC0
{
    char aUnknown00[8];
    Matrix_1408DACC0 tMatrix;                     // 0x08
    char aUnknown48[8];

    const Vector3_1408DACC0& GetAxis() const { return *(const Vector3_1408DACC0*)&tMatrix.a[12]; }
};
struct Views_1408DACC0
{
    const View_1408DACC0* pData;                  // 0x00
};

struct Scratch_1408DACC0
{
    unsigned char* pData;                   // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool Reserve(unsigned int nCount)
    {
        if (nCount <= nCapacity)
            return true;
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return sub_000000014077D890((ByteBuffer_14077C720*)this, nGrow);
    }
    __forceinline bool Resize(unsigned int nCount)
    {
        if (nCount > nSize)
        {
            if (!nCapacity)
            {
                if (!sub_000000014077D890((ByteBuffer_14077C720*)this, nCount))
                    return false;
            }
            else if (!Reserve(nCount))
                return false;
        }
        nSize = nCount;
        return true;
    }
};
struct Batch_1408DACC0
{
    char aUnknown000[0x4A8];
    unsigned int nNeeds;                    // 0x4A8
    char aUnknown4AC[0x14];
    ViewNeeds_1408DACC0* pViewNeeds;              // 0x4C0
    char aUnknown4C8[0x2A];
    bool bShared;                           // 0x4F2
    char aUnknown4F3[0x99];
    unsigned char nRenderFlags;             // 0x58C
    char aUnknown58D[0x6B];
    bool bSortable;                         // 0x5F8
    char aUnknown5F9[0xF];
    Tasks_1408D9F70 tTasks;                       // 0x608
    char aUnknown740[0x110];
    ViewJobs_1408DACC0* pViewJobs;                // 0x850
    unsigned int nViewJobs;                 // 0x858
    char aUnknown85C[0x4];
    IndexJob_1408D9F70 tIndices;                  // 0x860
    GeometryJob_1408DACC0 tGeometry;              // 0x9D0
    TexcoordJob_1408DACC0 tTexcoords;             // 0xA48
    FieldJob_1408DACC0 tFields;                   // 0xA80
    char aUnknownA90[0x238];
    Scratch_1408DACC0 tScratch;                   // 0xCC8

    bool Launch(void* pFrame, const Views_1408DACC0& tViews, void* pSync);
};

// Queues the jobs that fill the vertex and index buffers of a billboard batch, and starts them.
// 0x00000001408DACC0
bool Batch_1408DACC0::Launch(void* pFrame, const Views_1408DACC0& tViews, void* pSync)
{
    unsigned int nScratch = 0;
    for (unsigned int i = 0; i < nViewJobs; ++i)
    {
        ViewJobs_1408DACC0& tJobs = pViewJobs[i];
        const unsigned int nFlags = pViewNeeds[tJobs.nView].nFlags;
        if ((nFlags & 2) && tJobs.tGeometry.IsValid())
        {
            tJobs.tGeometry.tView = tViews.pData[i].tMatrix;
            tTasks.Add(&tJobs.tGeometry, &sub_0000000140E5D3F0);
        }
        if ((nFlags & 1) && !tJobs.tIndices.tOutput.IsEmpty())
        {
            tTasks.bSorted |= bSortable && (nRenderFlags & 2);
            tJobs.tIndices.vAxis = tViews.pData[i].GetAxis();
            nScratch += tJobs.tIndices.GetScratchSize(tTasks);
        }
    }
    if (!tScratch.Resize(nScratch))
        return false;
    unsigned char* pScratch = tScratch.pData;
    for (unsigned int i = 0; i < nViewJobs; ++i)
    {
        ViewJobs_1408DACC0& tJobs = pViewJobs[i];
        if ((pViewNeeds[tJobs.nView].nFlags & 1) && !tJobs.tIndices.tOutput.IsEmpty())
        {
            const unsigned int nSize = tJobs.tIndices.GetScratchSize(tTasks);
            unsigned char* const pOwn = nSize ? pScratch : nullptr;
            pScratch += nSize;
            if (!sub_0000000140E5DDA0(&tJobs.tIndices, &tTasks, pOwn, nScratch))
                return false;
        }
    }
    if (bShared)
    {
        if ((nNeeds & 2) && tGeometry.IsValid())
            tTasks.Add(&tGeometry, &sub_0000000140E5D3F0);
        if (tFields.IsValid())
            tTasks.Add(&tFields, &sub_0000000140E5E8D0);
        if ((nNeeds & 0x10) && tTexcoords.IsValid())
            tTasks.Add(&tTexcoords, &sub_0000000140E5D920);
        if ((nNeeds & 1) && !tIndices.tOutput.IsEmpty())
        {
            tIndices.nSortMode = 0;
            if (!sub_0000000140E5DDA0(&tIndices, &tTasks, nullptr, 0))
                return false;
        }
    }
    sub_0000000140E5BE50(&tTasks, pSync, true);
    return true;
}

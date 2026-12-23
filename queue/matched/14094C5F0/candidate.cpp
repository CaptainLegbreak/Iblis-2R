struct ByteBuffer_1407ED840;
bool sub_00000001407EE9B0(ByteBuffer_1407ED840* pThis, unsigned int nCapacity);   // 0x00000001407EE9B0
struct Array_14094E5A0;
struct Delegate_14094E5A0;
Array_14094E5A0* sub_000000014094E5A0(Array_14094E5A0* pArray, const Delegate_14094E5A0* pDelegate);   // 0x000000014094E5A0

template <typename T>
struct Iterator_14094C5F0
{
    T* p;                                   // 0x00
    unsigned int nStride;                   // 0x08

    Iterator_14094C5F0(T* pAt, unsigned int nBytes) : p(pAt), nStride(nBytes) {}
    T* operator->() const { return p; }
    bool operator!=(const Iterator_14094C5F0& t) const { return p != t.p; }
    Iterator_14094C5F0& operator++() { p = (T*)((char*)p + nStride); return *this; }
};
template <typename T>
struct Stream_14094C5F0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    bool IsEmpty() const { return !pData || !nCount; }
    Iterator_14094C5F0<T> Begin() const { return Iterator_14094C5F0<T>(pData, nStride); }
    Iterator_14094C5F0<T> End() const { return Iterator_14094C5F0<T>((T*)((char*)pData + nCount * nStride), nStride); }
};

struct Tasks_14094B8A0;
struct Vector3_14094C5F0
{
    float x;
    float y;
    float z;
};
// Generates the indices of a batch; where they must be sorted for the view it needs scratch memory.
struct IndexJob_14094B8A0
{
    int nSortMode;                          // 0x00 (0 never, 1 always, below 0 as the batch says)
    Vector3_14094C5F0 vAxis;                      // 0x04
    Stream_14094C5F0<void> tOutput;               // 0x10
    char aUnknown20[0x150];

    bool IsSorted(const Tasks_14094B8A0& tTasks) const;
    unsigned int GetScratchSize(const Tasks_14094B8A0& tTasks) const;
};
bool sub_0000000140EE2070(IndexJob_14094B8A0* pJob, Tasks_14094B8A0* pTasks, void* pScratch, unsigned int nScratchSize);   // 0x0000000140EE2070

struct Task_14094C5F0
{
    void* pObject;                          // 0x00
    void (*pfnRun)(void*);                  // 0x08
};
// The jobs to run for a batch.
struct Tasks_14094B8A0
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
        Task_14094C5F0 tTask;
        tTask.pfnRun = pfnRun;
        tTask.pObject = pObject;
        sub_000000014094E5A0((Array_14094E5A0*)this, (const Delegate_14094E5A0*)&tTask);
    }
};
void sub_0000000140EE0120(Tasks_14094B8A0* pTasks, void* pSync, bool bWait);   // 0x0000000140EE0120

template <unsigned int N>
inline unsigned int Align(unsigned int n)
{
    return (n + (N - 1)) & ~(N - 1);
}
inline bool IndexJob_14094B8A0::IsSorted(const Tasks_14094B8A0& tTasks) const
{
    if (nSortMode >= 0)
        return nSortMode != 0;
    return tTasks.bSorted;
}
inline unsigned int IndexJob_14094B8A0::GetScratchSize(const Tasks_14094B8A0& tTasks) const
{
    if (IsSorted(tTasks))
    {
        if (tTasks.bSegments)
            return (Align<2>(tTasks.nIndices) + Align<2>(tTasks.nIndices / 3) * 4) * 4;
        return Align<2>(tTasks.nParticles) * 16;
    }
    return 0;
}

struct Matrix_14094C5F0
{
    float a[16];
};
// Writes positions, normals and tangents.
struct GeometryJob_14094C5F0
{
    Matrix_14094C5F0 tView;                       // 0x00
    char aUnknown40[8];
    Stream_14094C5F0<void> tPositions;            // 0x48
    Stream_14094C5F0<void> tNormals;              // 0x58
    Stream_14094C5F0<void> tTangents;             // 0x68

    static void Run(void* pJob);
    bool IsValid() const
    {
        return (!tPositions.IsEmpty() || !tNormals.IsEmpty() || !tTangents.IsEmpty()) &&
               (tNormals.IsEmpty() || tNormals.nCount == tPositions.nCount) &&
               (tTangents.IsEmpty() || tTangents.nCount == tPositions.nCount);
    }
};
void sub_0000000140EE16C0(void* pJob);   // 0x0000000140EE16C0
// Writes the texture coordinates.
struct TexcoordJob_14094C5F0
{
    char aUnknown00[8];
    Stream_14094C5F0<void> tFirst;                // 0x08
    Stream_14094C5F0<void> tSecond;               // 0x18
    Stream_14094C5F0<void> tAtlas;                // 0x28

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
void sub_0000000140EE1BF0(void* pJob);   // 0x0000000140EE1BF0
// One additional field to write.
struct Field_14094C5F0
{
    char aUnknown00[0x10];
    unsigned int nCount;                    // 0x10
};
struct FieldJob_14094C5F0
{
    Stream_14094C5F0<Field_14094C5F0> tFields;          // 0x00

    bool IsValid() const
    {
        if (tFields.IsEmpty())
            return false;
        unsigned int nCount = 0;
        for (Iterator_14094C5F0<Field_14094C5F0> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount)
            {
                nCount = it->nCount;
                break;
            }
        }
        for (Iterator_14094C5F0<Field_14094C5F0> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount != nCount && it->nCount)
                return false;
        }
        return true;
    }
};
void sub_0000000140EE2BA0(void* pJob);   // 0x0000000140EE2BA0

// What a view of the batch has to generate.
struct ViewJobs_14094C5F0
{
    unsigned int nView;                     // 0x000
    IndexJob_14094B8A0 tIndices;                  // 0x008
    GeometryJob_14094C5F0 tGeometry;              // 0x178
};
struct ViewNeeds_14094C5F0
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnknown04;                // 0x04
};
struct View_14094C5F0
{
    char aUnknown00[8];
    Matrix_14094C5F0 tMatrix;                     // 0x08
    char aUnknown48[8];

    const Vector3_14094C5F0& GetAxis() const { return *(const Vector3_14094C5F0*)&tMatrix.a[12]; }
};
struct Views_14094C5F0
{
    const View_14094C5F0* pData;                  // 0x00
};

struct Scratch_14094C5F0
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
        return sub_00000001407EE9B0((ByteBuffer_1407ED840*)this, nGrow);
    }
    __forceinline bool Resize(unsigned int nCount)
    {
        if (nCount > nSize)
        {
            if (!nCapacity)
            {
                if (!sub_00000001407EE9B0((ByteBuffer_1407ED840*)this, nCount))
                    return false;
            }
            else if (!Reserve(nCount))
                return false;
        }
        nSize = nCount;
        return true;
    }
};
struct Batch_14094C5F0
{
    char aUnknown000[0x4A8];
    unsigned int nNeeds;                    // 0x4A8
    char aUnknown4AC[0x14];
    ViewNeeds_14094C5F0* pViewNeeds;              // 0x4C0
    char aUnknown4C8[0x2A];
    bool bShared;                           // 0x4F2
    char aUnknown4F3[0x99];
    unsigned char nRenderFlags;             // 0x58C
    char aUnknown58D[0x6B];
    bool bSortable;                         // 0x5F8
    char aUnknown5F9[0xF];
    Tasks_14094B8A0 tTasks;                       // 0x608
    char aUnknown740[0x110];
    ViewJobs_14094C5F0* pViewJobs;                // 0x850
    unsigned int nViewJobs;                 // 0x858
    char aUnknown85C[0x4];
    IndexJob_14094B8A0 tIndices;                  // 0x860
    GeometryJob_14094C5F0 tGeometry;              // 0x9D0
    TexcoordJob_14094C5F0 tTexcoords;             // 0xA48
    FieldJob_14094C5F0 tFields;                   // 0xA80
    char aUnknownA90[0x238];
    Scratch_14094C5F0 tScratch;                   // 0xCC8

    bool Launch(void* pFrame, const Views_14094C5F0& tViews, void* pSync);
};

// Queues the jobs that fill the vertex and index buffers of a billboard batch, and starts them.
// 0x000000014094C5F0
bool Batch_14094C5F0::Launch(void* pFrame, const Views_14094C5F0& tViews, void* pSync)
{
    unsigned int nScratch = 0;
    for (unsigned int i = 0; i < nViewJobs; ++i)
    {
        ViewJobs_14094C5F0& tJobs = pViewJobs[i];
        const unsigned int nFlags = pViewNeeds[tJobs.nView].nFlags;
        if ((nFlags & 2) && tJobs.tGeometry.IsValid())
        {
            tJobs.tGeometry.tView = tViews.pData[i].tMatrix;
            tTasks.Add(&tJobs.tGeometry, &sub_0000000140EE16C0);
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
        ViewJobs_14094C5F0& tJobs = pViewJobs[i];
        if ((pViewNeeds[tJobs.nView].nFlags & 1) && !tJobs.tIndices.tOutput.IsEmpty())
        {
            const unsigned int nSize = tJobs.tIndices.GetScratchSize(tTasks);
            unsigned char* const pOwn = nSize ? pScratch : nullptr;
            pScratch += nSize;
            if (!sub_0000000140EE2070(&tJobs.tIndices, &tTasks, pOwn, nScratch))
                return false;
        }
    }
    if (bShared)
    {
        if ((nNeeds & 2) && tGeometry.IsValid())
            tTasks.Add(&tGeometry, &sub_0000000140EE16C0);
        if (tFields.IsValid())
            tTasks.Add(&tFields, &sub_0000000140EE2BA0);
        if ((nNeeds & 0x10) && tTexcoords.IsValid())
            tTasks.Add(&tTexcoords, &sub_0000000140EE1BF0);
        if ((nNeeds & 1) && !tIndices.tOutput.IsEmpty())
        {
            tIndices.nSortMode = 0;
            if (!sub_0000000140EE2070(&tIndices, &tTasks, nullptr, 0))
                return false;
        }
    }
    sub_0000000140EE0120(&tTasks, pSync, true);
    return true;
}

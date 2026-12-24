struct ByteBuffer_14077C720;
bool sub_000000014077D890(ByteBuffer_14077C720* pThis, unsigned int nCapacity);   // 0x000000014077D890
struct Array_1408DCC70;
struct Delegate_1408DCC70;
Array_1408DCC70* sub_00000001408DCC70(Array_1408DCC70* pArray, const Delegate_1408DCC70* pDelegate);   // 0x00000001408DCC70

template <typename T>
struct Iterator_1408D9F70
{
    T* p;                                   // 0x00
    unsigned int nStride;                   // 0x08

    Iterator_1408D9F70(T* pAt, unsigned int nBytes) : p(pAt), nStride(nBytes) {}
    T* operator->() const { return p; }
    bool operator!=(const Iterator_1408D9F70& t) const { return p != t.p; }
    Iterator_1408D9F70& operator++() { p = (T*)((char*)p + nStride); return *this; }
};
template <typename T>
struct Stream_1408D9F70
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    bool IsEmpty() const { return !pData || !nCount; }
    Iterator_1408D9F70<T> Begin() const { return Iterator_1408D9F70<T>(pData, nStride); }
    Iterator_1408D9F70<T> End() const { return Iterator_1408D9F70<T>((T*)((char*)pData + nCount * nStride), nStride); }
};

struct Tasks_1408D9F70;
struct Vector3_1408D9F70
{
    float x;
    float y;
    float z;
};
// Generates the indices of a batch; where they must be sorted for the view it needs scratch memory.
struct IndexJob_1408D9F70
{
    int nSortMode;                          // 0x00 (0 never, 1 always, below 0 as the batch says)
    Vector3_1408D9F70 vAxis;                      // 0x04
    Stream_1408D9F70<void> tOutput;               // 0x10
    char aUnknown20[0x150];

    bool IsSorted(const Tasks_1408D9F70& tTasks) const;
    unsigned int GetScratchSize(const Tasks_1408D9F70& tTasks) const;
};
bool sub_0000000140E5DDA0(IndexJob_1408D9F70* pJob, Tasks_1408D9F70* pTasks, void* pScratch, unsigned int nScratchSize);   // 0x0000000140E5DDA0

struct Task_1408D9F70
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
        Task_1408D9F70 tTask;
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

struct Matrix_1408D9F70
{
    float a[16];
};
// Writes positions, normals and tangents.
struct GeometryJob_1408D9F70
{
    Matrix_1408D9F70 tView;                       // 0x00
    char aUnknown40[8];
    Stream_1408D9F70<void> tPositions;            // 0x48
    Stream_1408D9F70<void> tNormals;              // 0x58
    Stream_1408D9F70<void> tTangents;             // 0x68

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
struct TexcoordJob_1408D9F70
{
    char aUnknown00[8];
    Stream_1408D9F70<void> tFirst;                // 0x08
    Stream_1408D9F70<void> tSecond;               // 0x18
    Stream_1408D9F70<void> tAtlas;                // 0x28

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
struct Field_1408D9F70
{
    char aUnknown00[0x10];
    unsigned int nCount;                    // 0x10
};
struct FieldJob_1408D9F70
{
    Stream_1408D9F70<Field_1408D9F70> tFields;          // 0x00

    bool IsValid() const
    {
        if (tFields.IsEmpty())
            return false;
        unsigned int nCount = 0;
        for (Iterator_1408D9F70<Field_1408D9F70> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount)
            {
                nCount = it->nCount;
                break;
            }
        }
        for (Iterator_1408D9F70<Field_1408D9F70> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount != nCount && it->nCount)
                return false;
        }
        return true;
    }
};
void sub_0000000140E5E8D0(void* pJob);   // 0x0000000140E5E8D0

// What a view of the batch has to generate.
struct ViewJobs_1408D9F70
{
    unsigned int nView;                     // 0x000
    IndexJob_1408D9F70 tIndices;                  // 0x008
    GeometryJob_1408D9F70 tGeometry;              // 0x178
};
struct ViewNeeds_1408D9F70
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnknown04;                // 0x04
};
struct View_1408D9F70
{
    char aUnknown00[8];
    Matrix_1408D9F70 tMatrix;                     // 0x08
    char aUnknown48[8];

    const Vector3_1408D9F70& GetAxis() const { return *(const Vector3_1408D9F70*)&tMatrix.a[12]; }
};
struct Views_1408D9F70
{
    const View_1408D9F70* pData;                  // 0x00
};

struct Scratch_1408D9F70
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
struct Batch_1408D9F70
{
    char aUnknown000[0x1E8];
    unsigned int nNeeds;                    // 0x1E8
    char aUnknown1EC[0x14];
    ViewNeeds_1408D9F70* pViewNeeds;              // 0x200
    char aUnknown208[0x2A];
    bool bShared;                           // 0x232
    char aUnknown233[0x99];
    unsigned char nRenderFlags;             // 0x2CC
    char aUnknown2CD[0x6B];
    bool bSortable;                         // 0x338
    char aUnknown339[0xF];
    Tasks_1408D9F70 tTasks;                       // 0x348
    char aUnknown480[0x110];
    ViewJobs_1408D9F70* pViewJobs;                // 0x590
    unsigned int nViewJobs;                 // 0x598
    char aUnknown59C[0x4];
    IndexJob_1408D9F70 tIndices;                  // 0x5A0
    GeometryJob_1408D9F70 tGeometry;              // 0x710
    TexcoordJob_1408D9F70 tTexcoords;             // 0x788
    FieldJob_1408D9F70 tFields;                   // 0x7C0
    char aUnknown7D0[0x238];
    Scratch_1408D9F70 tScratch;                   // 0xA08

    bool Launch(void* pFrame, const Views_1408D9F70& tViews, void* pSync);
};

// Queues the jobs that fill the vertex and index buffers of a billboard batch, and starts them.
// 0x00000001408D9F70
bool Batch_1408D9F70::Launch(void* pFrame, const Views_1408D9F70& tViews, void* pSync)
{
    unsigned int nScratch = 0;
    for (unsigned int i = 0; i < nViewJobs; ++i)
    {
        ViewJobs_1408D9F70& tJobs = pViewJobs[i];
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
        ViewJobs_1408D9F70& tJobs = pViewJobs[i];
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

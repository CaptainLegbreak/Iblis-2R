struct ByteBuffer_14077C720;
bool sub_000000014077D890(ByteBuffer_14077C720* pThis, unsigned int nCapacity);   // 0x000000014077D890
struct Array_1408DCC70;
struct Delegate_1408DCC70;
Array_1408DCC70* sub_00000001408DCC70(Array_1408DCC70* pArray, const Delegate_1408DCC70* pDelegate);   // 0x00000001408DCC70

extern "C" void* __cdecl memset(void* pMemory, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

template <typename T>
struct Iterator_1408DB560
{
    T* p;                                   // 0x00
    unsigned int nStride;                   // 0x08

    Iterator_1408DB560(T* pAt, unsigned int nBytes) : p(pAt), nStride(nBytes) {}
    T* operator->() const { return p; }
    bool operator!=(const Iterator_1408DB560& t) const { return p != t.p; }
    Iterator_1408DB560& operator++() { p = (T*)((char*)p + nStride); return *this; }
};
template <typename T>
struct Stream_1408DB560
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    bool IsEmpty() const { return !pData || !nCount; }
    void Clear() { memset(pData, 0, nStride ? nStride * nCount : 12); }
    Iterator_1408DB560<T> Begin() const { return Iterator_1408DB560<T>(pData, nStride); }
    Iterator_1408DB560<T> End() const { return Iterator_1408DB560<T>((T*)((char*)pData + nCount * nStride), nStride); }
};

struct Tasks_1408DB560;
struct Vector3_1408DB560
{
    float x;
    float y;
    float z;
};
// Generates the indices of a batch; where they must be sorted for the view it needs scratch memory.
struct IndexJob_1408DB560
{
    int nSortMode;                          // 0x00 (0 never, 1 always, below 0 as the batch says)
    Vector3_1408DB560 vAxis;                      // 0x04
    Stream_1408DB560<void> tOutput;               // 0x10
    char aUnknown20[0x150];

    bool IsSorted(const Tasks_1408DB560& tTasks) const;
    unsigned int GetScratchSize(const Tasks_1408DB560& tTasks) const;
};
struct ListenerList_140E673B0;
struct Listener_140E673B0
{
    bool Register(ListenerList_140E673B0* pList, void* pContextIn, int nContextIn);   // 0x0000000140E673B0
};
inline bool StartIndexJob(IndexJob_1408DB560* pJob, Tasks_1408DB560* pTasks, void* pScratch, unsigned int nScratchSize)
{
    return reinterpret_cast<Listener_140E673B0*>(pJob)->Register(reinterpret_cast<ListenerList_140E673B0*>(pTasks), pScratch, (int)nScratchSize);
}

struct Task_1408DB560
{
    void* pObject;                          // 0x00
    void (*pfnRun)(void*);                  // 0x08
};
// The jobs to run for a batch.
struct Tasks_1408DB560
{
    char aList[0xD4];                       // 0x000
    bool bSorted;                           // 0x0D4
    char aUnknownD5[0x23];
    unsigned int nTriangles;                // 0x0F8
    char aUnknownFC[0x2C];
    void Add(void* pObject, void (*pfnRun)(void*))
    {
        Task_1408DB560 tTask;
        tTask.pfnRun = pfnRun;
        tTask.pObject = pObject;
        sub_00000001408DCC70((Array_1408DCC70*)this, (const Delegate_1408DCC70*)&tTask);
    }
};
void sub_0000000140E65C90(Tasks_1408DB560* pTasks, void* pSync, bool bWait);   // 0x0000000140E65C90

template <unsigned int N>
inline unsigned int Align(unsigned int n)
{
    return (n + (N - 1)) & ~(N - 1);
}
inline bool IndexJob_1408DB560::IsSorted(const Tasks_1408DB560& tTasks) const
{
    if (nSortMode >= 0)
        return nSortMode != 0;
    return tTasks.bSorted;
}
inline unsigned int IndexJob_1408DB560::GetScratchSize(const Tasks_1408DB560& tTasks) const
{
    if (IsSorted(tTasks))
        return (tTasks.nTriangles + Align<2>(tTasks.nTriangles) * 4) * 4;
    return 0;
}

struct Matrix_1408DB560
{
    float a[16];
};
// The verified body of the test, in this unit so that the compiler sees which registers it leaves alone.
namespace
{
struct Slot_1408B8E40
{
    void* pData;                        // 0x00
    int nCount;                         // 0x08

    bool IsSet() const { return pData && nCount; }
};

struct Object_1408B8E40
{
    char _unk0x00[0x48];
    Slot_1408B8E40 aSlots[5];           // 0x48

    bool sub_00000001408B8E40() const;
};

// 0x00000001408B8E40
__declspec(noinline) bool Object_1408B8E40::sub_00000001408B8E40() const
{
    if (!aSlots[0].IsSet() && !aSlots[1].IsSet() && !aSlots[2].IsSet() && !aSlots[3].IsSet() && !aSlots[4].IsSet())
        return true;
    if (aSlots[1].IsSet() && aSlots[1].nCount != aSlots[0].nCount)
        return true;
    if (aSlots[2].IsSet() && aSlots[2].nCount != aSlots[0].nCount)
        return true;
    if (aSlots[3].IsSet() && aSlots[3].nCount != aSlots[0].nCount)
        return true;
    if (aSlots[4].IsSet() && aSlots[4].nCount != aSlots[0].nCount)
        return true;
    return false;
}
}

// Writes positions, normals and tangents.
struct GeometryJob_1408DB560
{
    Matrix_1408DB560 tView;                       // 0x00
    char aUnknown40[8];
    Stream_1408DB560<void> tPositions;            // 0x48
    Stream_1408DB560<void> tNormals;              // 0x58
    Stream_1408DB560<void> tTangents;             // 0x68

    char aUnknown78[0x20];
    bool IsValid() const { return !reinterpret_cast<const Object_1408B8E40*>(this)->sub_00000001408B8E40(); }
};
void sub_0000000140E669B0(void* pJob);   // 0x0000000140E669B0
// Writes the texture coordinates.
struct TexcoordJob_1408DB560
{
    Stream_1408DB560<void> tFirst;                // 0x00
    char aUnknown10[8];
    Stream_1408DB560<void> tSecond;               // 0x18
    Stream_1408DB560<void> tAtlas;                // 0x28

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
void sub_0000000140E66C50(void* pJob);   // 0x0000000140E66C50
// One additional field to write.
struct Field_1408DB560
{
    char aUnknown00[0x10];
    unsigned int nCount;                    // 0x10
};
struct FieldJob_1408DB560
{
    Stream_1408DB560<Field_1408DB560> tFields;          // 0x00

    bool IsValid() const
    {
        if (tFields.IsEmpty())
            return false;
        unsigned int nCount = 0;
        for (Iterator_1408DB560<Field_1408DB560> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount)
            {
                nCount = it->nCount;
                break;
            }
        }
        for (Iterator_1408DB560<Field_1408DB560> it = tFields.Begin(), itEnd = tFields.End(); it != itEnd; ++it)
        {
            if (it->nCount != nCount && it->nCount)
                return false;
        }
        return true;
    }
};
void sub_0000000140E67C30(void* pJob);   // 0x0000000140E67C30

// What a view of the batch has to generate.
struct ViewJobs_1408DB560
{
    unsigned int nView;                     // 0x000
    IndexJob_1408DB560 tIndices;                  // 0x008
    GeometryJob_1408DB560 tGeometry;              // 0x178
};
struct ViewNeeds_1408DB560
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnknown04;                // 0x04
};
struct View_1408DB560
{
    char aUnknown00[8];
    Matrix_1408DB560 tMatrix;                     // 0x08
    char aUnknown48[8];

    const Vector3_1408DB560& GetAxis() const { return *(const Vector3_1408DB560*)&tMatrix.a[12]; }
};
struct Views_1408DB560
{
    const View_1408DB560* pData;                  // 0x00
};

struct Scratch_1408DB560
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
// One more stream of its own to write.
struct StreamJob_1408DB560
{
    Stream_1408DB560<void> tOutput;         // 0x00
};
void sub_0000000140E671F0(void* pJob);   // 0x0000000140E671F0

struct Batch_1408DB560
{
    char aUnknownBase[0x2C0];
    char aUnknown2C0[0x1E8];
    unsigned int nNeeds;                    // 0x4A8
    char aUnknown4AC[0x14];
    ViewNeeds_1408DB560* pViewNeeds;        // 0x4C0
    char aUnknown4C8[0xC4];
    unsigned char nRenderFlags;             // 0x58C
    char aUnknown58D[0x73];
    bool bSortable;                         // 0x600
    char aUnknown601[0xF];
    Tasks_1408DB560 tTasks;                 // 0x610
    ViewJobs_1408DB560* pViewJobs;          // 0x738
    unsigned int nViewJobs;                 // 0x740
    char aUnknown744[0x4];
    IndexJob_1408DB560 tIndices;            // 0x748
    GeometryJob_1408DB560 tGeometry;        // 0x8B8
    TexcoordJob_1408DB560 tTexcoords;       // 0x950
    StreamJob_1408DB560 tStream;            // 0x988
    FieldJob_1408DB560 tFields;             // 0x998
    char aUnknown9A8[0x20];
    Scratch_1408DB560 tScratch;             // 0x9C8

    bool Launch(void* pFrame, const Views_1408DB560& tViews, void* pSync);
};

// Queues the jobs that fill the vertex and index buffers of a triangle batch, and starts them.
// 0x00000001408DB560
bool Batch_1408DB560::Launch(void* pFrame, const Views_1408DB560& tViews, void* pSync)
{
    unsigned int nScratch = 0;
    if ((nNeeds & 2) && tGeometry.IsValid())
        tTasks.Add(&tGeometry, &sub_0000000140E669B0);
    for (unsigned int i = 0; i < nViewJobs; ++i)
    {
        ViewJobs_1408DB560& tJobs = pViewJobs[i];
        // non-original: a one-member struct decides which register the flags and the count of scratch bytes get
        struct { unsigned int v; } tFlags = { pViewNeeds[tJobs.nView].nFlags };
        const unsigned int& nFlags = tFlags.v;
        if ((nFlags & 2) && tJobs.tGeometry.IsValid())
        {
            tJobs.tGeometry.tView = tViews.pData[i].tMatrix;
            tJobs.tGeometry.tPositions.Clear();
            tTasks.Add(&tJobs.tGeometry, &sub_0000000140E669B0);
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
        ViewJobs_1408DB560& tJobs = pViewJobs[i];
        if ((pViewNeeds[tJobs.nView].nFlags & 1) && !tJobs.tIndices.tOutput.IsEmpty())
        {
            const unsigned int nSize = tJobs.tIndices.GetScratchSize(tTasks);
            unsigned char* const pOwn = nSize ? pScratch : nullptr;
            pScratch += nSize;
            if (!StartIndexJob(&tJobs.tIndices, &tTasks, pOwn, nScratch))
                return false;
        }
    }
    if (tFields.IsValid())
        tTasks.Add(&tFields, &sub_0000000140E67C30);
    if ((nNeeds & 0x10) && tTexcoords.IsValid())
        tTasks.Add(&tTexcoords, &sub_0000000140E66C50);
    if ((nNeeds & 0x80) && !tStream.tOutput.IsEmpty())
        tTasks.Add(&tStream, &sub_0000000140E671F0);
    if ((nNeeds & 1) && !tIndices.tOutput.IsEmpty())
    {
        tIndices.nSortMode = 0;
        if (!StartIndexJob(&tIndices, &tTasks, nullptr, 0))
            return false;
    }
    sub_0000000140E65C90(&tTasks, pSync, true);
    return true;
}

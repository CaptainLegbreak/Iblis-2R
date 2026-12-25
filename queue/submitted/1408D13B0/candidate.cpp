// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Batch_1408D13B0;
// non-original: stands in for inlined code with a byte buffer that the compiler drops again, so that the function saves its
// registers as the original does.
__forceinline void DroppedBuffer_1408D13B0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}
struct Pages_1408D13B0;
struct Vector3_1408D13B0
{
    float x;
    float y;
    float z;

    __forceinline Vector3_1408D13B0 operator*(float f) const { return Vector3_1408D13B0{ f * x, f * y, f * z }; }
    __forceinline Vector3_1408D13B0& operator-=(const Vector3_1408D13B0& t)
    {
        x -= t.x;
        y -= t.y;
        z -= t.z;
        return *this;
    }
};
struct Box_1408D13B0
{
    Vector3_1408D13B0 vMin;                 // 0x00
    Vector3_1408D13B0 vMax;                 // 0x0C
};
// A view of the scene.
struct View_1408D13B0
{
    char aUnknown00[0x28];
    Vector3_1408D13B0 vOrigin;              // 0x28
    char aUnknown34[0x1C];
};
struct Views_1408D13B0
{
    const View_1408D13B0* pData;            // 0x00
    unsigned int nCount;                    // 0x08
};
// non-original: a reference held in a class of its own; the compiler then reads the parameter where it is first used.
struct ViewsRef_1408D13B0
{
    const Views_1408D13B0* pViews;

    __forceinline ViewsRef_1408D13B0(const Views_1408D13B0& t) : pViews(&t) {}
};
// A draw call: which view it belongs to and the box around what it draws.
struct DrawCall_1408D13B0
{
    char aUnknown00[0x18];
    unsigned int nView;                     // 0x18
    Box_1408D13B0 tBox;                     // 0x1C
    char aUnknown34[0x34];
};
struct DrawCalls_1408D13B0
{
    DrawCall_1408D13B0* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};

// The buffers one kind of job works on: two streams, for the batch as a whole and for each view.
struct Pair_1408D13B0
{
    void* pFirst;                           // 0x00
    unsigned long long nFirst;              // 0x08
    void* pSecond;                          // 0x10
    unsigned long long nSecond;             // 0x18

    Pair_1408D13B0() : pFirst(nullptr), nFirst(0), pSecond(nullptr), nSecond(0) {}
    __forceinline bool HasFirst() const { return pFirst && (unsigned int)nFirst; }
    __forceinline bool HasSecond() const { return pSecond && (unsigned int)nSecond; }
    __forceinline bool HasAny() const { return HasFirst() || HasSecond(); }
    __forceinline bool HasBoth() const { return HasFirst() && HasSecond(); }
    __forceinline bool HasOne() const { return HasAny() && !HasBoth(); }
};
struct Sizes_1408D13B0 : Pair_1408D13B0
{
    float fWidth;                           // 0x20
    float fHeight;                          // 0x24

    Sizes_1408D13B0() : fWidth(1.0f), fHeight(1.0f) {}
};
struct Jobs_1408D13B0 : Pair_1408D13B0
{
};

struct Array_140954F20;
struct Registry_140E61060;
struct State_140E60310;
struct Object_140958EC0;
void sub_0000000140954F20(Array_140954F20* pArray, void* pObject);   // 0x0000000140954F20
bool sub_0000000140E61060(void* pObject, Registry_140E61060* pRegistry);   // 0x0000000140E61060
void sub_0000000140E60310(State_140E60310* pState, bool bContinue);   // 0x0000000140E60310
bool sub_0000000140958EC0(Object_140958EC0* pObject);   // 0x0000000140958EC0
void sub_0000000140E5FC50(void* pTasks, void* pSync);   // 0x0000000140E5FC50
bool sub_00000001408B8F00(const Jobs_1408D13B0* pJobs);   // 0x00000001408B8F00
bool sub_00000001409586D0(void* pSetup, void* pContext, void* pUnused, Sizes_1408D13B0* pSizes, unsigned int* pNeeds);   // 0x00000001409586D0

template <class T>
struct View_1408D5280;
struct Batch_1408D5280
{
    bool Setup(void* pContext, const View_1408D5280<void*>& tViews, bool bSort);   // 0x00000001408D5280
};
struct List_1408D5470;
struct EntryArray_1408CE160;
struct UIntArray_1408D5470;
struct Owner_1408D5470
{
    bool AddEntries(const List_1408D5470& tItems, EntryArray_1408CE160& tEntries, UIntArray_1408D5470& tMasks);   // 0x00000001408D5470
};

// The jobs that fill the batch's buffers on the processor.
struct Tasks_1408D13B0
{
    char aUnknown00[0x38];
    void* pTarget;                          // 0x38
    int nEnabled;                           // 0x40
    char aUnknown44[0x4C];

    __forceinline bool CanRun() const { return pTarget && nEnabled; }
};

struct Batch_1408D13B0
{
    char aUnknown000[8];
    char aSetup[0x28];                      // 0x008
    void* pExtra;                           // 0x030
    unsigned int nExtra;                    // 0x038
    char aUnknown03C[0x1A5];
    bool bGpu;                              // 0x1E1
    char aUnknown1E2[6];
    unsigned int nNeeds;                    // 0x1E8
    char aUnknown1EC[0xE8];
    float fOffset;                          // 0x2D4
    char aUnknown2D8[0x58];
    Tasks_1408D13B0 tTasks;                 // 0x330
    Sizes_1408D13B0 tSizes;                 // 0x3C0
    Jobs_1408D13B0 tJobs;                   // 0x3E8
    bool bStarted;                          // 0x408
    Tasks_1408D13B0* pTasks;                // 0x410
};

// What to do in one call.
enum
{
    STEP_SETUP = 4,
    STEP_ALLOCATE = 8,
    STEP_START = 0x10,
    STEP_WAIT = 0x20,
    STEP_FINISH = 0x40,
    STEP_DRAW = 0x80
};

struct Renderer_1408D13B0
{
    char aUnknown000[0x32C];
    bool bReady;                            // 0x32C

    bool Run(Batch_1408D13B0* pBatch, DrawCalls_1408D13B0& tCalls, void* pMasks, bool bSort, void* pContext, const Views_1408D13B0& tViews,
             unsigned int nSteps, void* pSync);
};

// Takes a batch of particles through the steps asked for: works out what it needs, gets the buffers, starts the jobs that fill
// them, waits for those, adds its draw calls (with their boxes moved towards the camera) and lets go of the buffers. Returns false
// when a step fails.
// 0x00000001408D13B0
bool Renderer_1408D13B0::Run(Batch_1408D13B0* pBatch, DrawCalls_1408D13B0& tCalls, void* pMasks, bool bSort, void* pContext,
                             const Views_1408D13B0& tViews, unsigned int nSteps, void* pSync)
{
    DroppedBuffer_1408D13B0(3);
    if (nSteps & STEP_SETUP)
    {
        if (!reinterpret_cast<Batch_1408D5280*>(pBatch)->Setup(pContext, reinterpret_cast<const View_1408D5280<void*>&>(tCalls), bSort))
            return false;
        bReady = false;
    }
    if (nSteps & STEP_ALLOCATE)
    {
        unsigned int* const pNeeds = &pBatch->nNeeds;
        if (pBatch->bGpu)
            return false;
        new (&pBatch->tSizes) Sizes_1408D13B0;
        new (&pBatch->tJobs) Jobs_1408D13B0;
        pBatch->bStarted = false;
        pBatch->pTasks = &pBatch->tTasks;
        if (!sub_00000001409586D0(pBatch->aSetup, pContext, nullptr, &pBatch->tSizes, pNeeds))
            return false;
    }
    if (nSteps & STEP_START)
    {
        if (!pBatch->bGpu)
        {
            if (pBatch->tJobs.HasAny() && sub_00000001408B8F00(&pBatch->tJobs))
            {
                if (!pBatch->tTasks.CanRun())
                    return false;
                sub_0000000140954F20(reinterpret_cast<Array_140954F20*>(&pBatch->tTasks), &pBatch->tJobs);
            }
            if ((pBatch->nNeeds & 0x200) && pBatch->tSizes.HasOne())
            {
                if (!sub_0000000140E61060(&pBatch->tSizes, reinterpret_cast<Registry_140E61060*>(&pBatch->tTasks)))
                    return false;
            }
            if (pBatch->nExtra > 0)
                sub_0000000140954F20(reinterpret_cast<Array_140954F20*>(&pBatch->tTasks), &pBatch->pExtra);
            sub_0000000140E5FC50(&pBatch->tTasks, pSync);
        }
        else if (pBatch->nExtra > 0)
            sub_0000000140954F20(nullptr, &pBatch->pExtra);
    }
    if ((nSteps & STEP_WAIT) && !pBatch->bGpu)
        sub_0000000140E60310(reinterpret_cast<State_140E60310*>(&pBatch->tTasks), false);
    if (nSteps & STEP_DRAW)
    {
        const ViewsRef_1408D13B0 tRef(tViews);
        const unsigned int nFirst = tCalls.nCount;
        if (!reinterpret_cast<Owner_1408D5470*>(pBatch)->AddEntries(reinterpret_cast<const List_1408D5470&>(*tRef.pViews),
                                                                   reinterpret_cast<EntryArray_1408CE160&>(tCalls),
                                                                   *reinterpret_cast<UIntArray_1408D5470*>(pMasks)))
            return false;
        const float fOffset = pBatch->fOffset;
        if (fOffset != 0.0f)
        {
            for (unsigned int i = nFirst; i < tCalls.nCount; ++i)
            {
                const Vector3_1408D13B0 vOffset = tRef.pViews->pData[tCalls.pData[i].nView].vOrigin * fOffset;
                Vector3_1408D13B0& vMin = tCalls.pData[i].tBox.vMin;
                Vector3_1408D13B0& vMax = tCalls.pData[i].tBox.vMax;
                vMin -= vOffset;
                vMax -= vOffset;
            }
        }
    }
    if ((nSteps & STEP_FINISH) && !sub_0000000140958EC0(reinterpret_cast<Object_140958EC0*>(pBatch->aSetup)))
        return false;
    return true;
}

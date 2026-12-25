// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Batch_1408D0560;
// non-original: stands in for inlined code with a byte buffer that the compiler drops again, so that the function saves its
// registers as the original does.
__forceinline void DroppedBuffer_1408D0560(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}
struct EntryArray_1408CE160;
struct Vector3_1408D0560
{
    float x;
    float y;
    float z;

    __forceinline Vector3_1408D0560 operator*(float f) const { return Vector3_1408D0560{ f * x, f * y, f * z }; }
    __forceinline Vector3_1408D0560& operator-=(const Vector3_1408D0560& t)
    {
        x -= t.x;
        y -= t.y;
        z -= t.z;
        return *this;
    }
};
struct Box_1408D0560
{
    Vector3_1408D0560 vMin;                 // 0x00
    Vector3_1408D0560 vMax;                 // 0x0C
};
// A view of the scene.
struct View_1408D0560
{
    char aUnknown00[0x28];
    Vector3_1408D0560 vOrigin;              // 0x28
    char aUnknown34[0x1C];
};
struct Views_1408D0560
{
    const View_1408D0560* pData;            // 0x00
    unsigned int nCount;                    // 0x08
};
// A draw call: which view it belongs to and the box around what it draws.
struct DrawCall_1408D0560
{
    char aUnknown00[0x18];
    unsigned int nView;                     // 0x18
    Box_1408D0560 tBox;                     // 0x1C
    char aUnknown34[0x34];
};
struct DrawCalls_1408D0560
{
    DrawCall_1408D0560* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Owner_1408D3A00
{
    bool AddEntry(EntryArray_1408CE160& tEntries) const;   // 0x00000001408D3A00
};
struct Object_140958EC0;
bool sub_0000000140958EC0(Object_140958EC0* pObject);   // 0x0000000140958EC0

template <class T>
struct View_1408D3490;
struct Batch_1408D3490
{
    bool Setup(void* pContext, const View_1408D3490<void*>& tViews, bool bSort);   // 0x00000001408D3490
};
struct Batch_1408D3740
{
    bool Allocate();                        // 0x00000001408D3740
};
struct Source_1408DA540;
struct Task_1408DA540
{
    bool Start(void* pUnused, Source_1408DA540* const* ppSources, void* pContext);   // 0x00000001408DA540
};
struct Views_1408D9F70;
struct Batch_1408D9F70
{
    bool Launch(void* pFrame, const Views_1408D9F70& tViews, void* pSync);   // 0x00000001408D9F70
};
struct State_140E58920;
void sub_0000000140E58920(State_140E58920* pState, bool bContinue);   // 0x0000000140E58920
struct State_140E5D280;
void sub_0000000140E5D280(State_140E5D280* pState, bool bContinue);   // 0x0000000140E5D280

struct Batch_1408D0560
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual bool AddEntries(const Views_1408D0560& tViews, DrawCalls_1408D0560& tCalls, void* pMasks);   // 0x60

    char aSetup[0x1D9];                     // 0x008
    bool bGpu;                              // 0x1E1
    char aUnknown1E2[0xF2];
    float fOffset;                          // 0x2D4
    char aUnknown2D8[0x60];
    bool bPerView;                          // 0x338
    char aUnknown339[0xB];
    unsigned int nMode;                     // 0x344
    char aFirst[0x170];                     // 0x348
    char aSecond[1];                        // 0x4B8

    __forceinline bool HasStreams() const { return nMode > 0 && !bGpu; }
    __forceinline bool HasBillboards() const { return (int)nMode == 0; }
    // Starts the jobs that fill the buffers.
    __forceinline bool Start(const Views_1408D0560& tViews, void* pSync)
    {
        // The callees don't read their first argument, and what the original passed isn't known.
        if (HasStreams())
            return reinterpret_cast<Task_1408DA540*>(this)->Start(nullptr, reinterpret_cast<Source_1408DA540* const*>(&tViews), pSync);
        if (HasBillboards())
            return reinterpret_cast<Batch_1408D9F70*>(this)->Launch(nullptr, reinterpret_cast<const Views_1408D9F70&>(tViews), pSync);
        return true;
    }
    // Waits for them.
    __forceinline void Wait()
    {
        if (HasStreams())
            sub_0000000140E58920(reinterpret_cast<State_140E58920*>(aSecond), false);
        else if (HasBillboards())
            sub_0000000140E5D280(reinterpret_cast<State_140E5D280*>(aFirst), false);
    }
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

struct Renderer_1408D0560
{
    char aUnknown000[0x334];
    bool bReady;                            // 0x334

    bool Run(Batch_1408D0560* pBatch, DrawCalls_1408D0560& tCalls, void* pMasks, bool bSort, void* pContext, const Views_1408D0560& tViews,
             unsigned int nSteps, void* pSync);
};

// Takes a batch of particles through the steps asked for: works out what it needs, gets the buffers, starts the jobs that fill
// them, waits for those, adds its draw calls (with their boxes moved towards the camera) and lets go of the buffers. Returns false
// when a step fails.
// 0x00000001408D0560
bool Renderer_1408D0560::Run(Batch_1408D0560* pBatch, DrawCalls_1408D0560& tCalls, void* pMasks, bool bSort, void* pContext,
                             const Views_1408D0560& tViews, unsigned int nSteps, void* pSync)
{
    DroppedBuffer_1408D0560(3);
    if (nSteps & STEP_SETUP)
    {
        if (!reinterpret_cast<Batch_1408D3490*>(pBatch)->Setup(pContext, reinterpret_cast<const View_1408D3490<void*>&>(tViews), bSort))
            return false;
        bReady = false;
    }
    if (nSteps & STEP_ALLOCATE)
    {
        if (!reinterpret_cast<Batch_1408D3740*>(pBatch)->Allocate())
            return false;
    }
    if (nSteps & STEP_START)
    {
        if (!pBatch->Start(tViews, pSync))
            return false;
    }
    if (nSteps & STEP_WAIT)
        pBatch->Wait();
    if (nSteps & STEP_DRAW)
    {
        const unsigned int nFirst = tCalls.nCount;
        if (!(!pBatch->bPerView ? reinterpret_cast<const Owner_1408D3A00*>(pBatch)->AddEntry(reinterpret_cast<EntryArray_1408CE160&>(tCalls)) : pBatch->AddEntries(tViews, tCalls, pMasks)))
            return false;
        const float fOffset = pBatch->fOffset;
        if (fOffset != 0.0f)
        {
            for (unsigned int i = nFirst; i < tCalls.nCount; ++i)
            {
                const Vector3_1408D0560 vOffset = tViews.pData[tCalls.pData[i].nView].vOrigin * fOffset;
                Vector3_1408D0560& vMin = tCalls.pData[i].tBox.vMin;
                Vector3_1408D0560& vMax = tCalls.pData[i].tBox.vMax;
                vMin -= vOffset;
                vMax -= vOffset;
            }
        }
    }
    if ((nSteps & STEP_FINISH) && !sub_0000000140958EC0(reinterpret_cast<Object_140958EC0*>(pBatch->aSetup)))
        return false;
    return true;
}

// Makes a pipeline state object from its description: refuses a description of the wrong size, allocates the object, initializes
// it and hands out pointers to it and to the resources of its three tables.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04

    ErrorInfo_0000000140A31210() {}
    ErrorInfo_0000000140A31210(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct Allocator_140A3B5A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Object_140A3B860;
struct Scope_140A3B860
{
    char aData[0x88];
    Scope_140A3B860(Object_140A3B860* pObject);   // 0x0000000140A3B130
};
struct Device_140A3B5A0
{
    void* pVtbl;                            // 0x00
    void* p08;                              // 0x08
    Allocator_140A3B5A0* pAllocator;        // 0x10
    void* pLog;                             // 0x18
};
struct Queries_140A20230
{
    char aData[0x1E0];
    Queries_140A20230(Device_140A3B5A0* pDevice);   // 0x0000000140A20230
};
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141769980[];   // 0x0000000141769980

struct Description_140A3B5A0
{
    char pad00[0x58];
    unsigned int nSize;                     // 0x58
};
struct Blend_140A3B5A0
{
    void* p00;
    void* p08;
    int n10;
};
struct Parameters_140A3B5A0
{
    char pad00[0x28];
    Blend_140A3B5A0 tBlend;                 // 0x28
    char pad40[0x20];
    bool b60;                               // 0x60
    void* p68;                              // 0x68
};
struct View_140A3B5A0 { char aData[0xD8]; };
struct Buffer_140A3B5A0 { char aData[0xD0]; };
struct State_140A3B5A0;
struct States_140A3B5A0
{
    State_140A3B5A0* pState;                // 0x00
    View_140A3B5A0* apViews[8];             // 0x08
    Buffer_140A3B5A0* apInputs[8];          // 0x48
    Buffer_140A3B5A0* apOutputs[8];         // 0x88
};
struct Child_140A3B5A0
{
    const void* pVtbl;                      // 0x00
    Device_140A3B5A0* pDevice;              // 0x08
    Allocator_140A3B5A0* pAllocator;        // 0x10
    void* pLog;                             // 0x18

    Child_140A3B5A0(Device_140A3B5A0* p) : pVtbl(g_00000001417320E0), pDevice(p), pAllocator(p->pAllocator), pLog(p->pLog) {}
};
struct StateBase_140A3B5A0 : Child_140A3B5A0
{
    StateBase_140A3B5A0(Device_140A3B5A0* p) : Child_140A3B5A0(p) { pVtbl = g_0000000141769980; }
};
struct Table_140A3B5A0
{
    bool b00;                               // 0x00
    bool b01;                               // 0x01
    unsigned long long nGrowth;             // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    float fScale;                           // 0x20

    Table_140A3B5A0() : b00(false), b01(false), nGrowth(8), p10(nullptr), p18(nullptr), fScale(1.0f) { }
};
struct Factory_140A3B5A0;
struct Zeros_140A3B5A0
{
    char aData[0x1B8];
    Zeros_140A3B5A0() { memset(this, 0, sizeof(*this)); }
};
struct State_140A3B5A0 : StateBase_140A3B5A0
{
    Factory_140A3B5A0* pFactory;            // 0x020
    Description_140A3B5A0* pDescription;    // 0x028
    char pad30[8];
    Scope_140A3B860 tScope;                 // 0x038
    Zeros_140A3B5A0 tZeros;                 // 0x0C0
    char pad278[8];
    void* p280;
    void* p288;
    View_140A3B5A0* pViews;                 // 0x290
    Buffer_140A3B5A0* pInputs;              // 0x298
    Buffer_140A3B5A0* pOutputs;             // 0x2A0
    unsigned int nViews;                    // 0x2A8
    unsigned int nInputs;                   // 0x2AC
    unsigned int nOutputs;                  // 0x2B0
    int n2B4;
    Blend_140A3B5A0 tBlend;                 // 0x2B8
    Queries_140A20230 tQueries;             // 0x2D0
    Table_140A3B5A0 tTable;                 // 0x4B0
    bool b4D8;
    bool b4D9;
    void* p4E0;
    void* p4E8;
    void* p4F0;
    void* p4F8;
    void* p500;
    void* p508;
    void* p510;
    int n518;
    void* p520;
    void* p528;
    void* p530;
    void* p538;
    void* p540;
    char pad548[0x20];

    State_140A3B5A0(Factory_140A3B5A0* pFactoryIn, Description_140A3B5A0* pDescriptionIn, const Parameters_140A3B5A0* pParameters);
    ErrorInfo_0000000140A31210 sub_0000000140A3C4D0(Description_140A3B5A0* pDescriptionIn, const Parameters_140A3B5A0* pParameters, void* pCache);   // 0x0000000140A3C4D0
};
static_assert(sizeof(State_140A3B5A0) == 0x568, "allocated size");
struct Destroyable_140A3B5A0 { virtual void Destroy(int nFlags); };

struct Factory_140A3B5A0
{
    void* pVtbl;                            // 0x00
    Device_140A3B5A0* pDevice;              // 0x08
    Allocator_140A3B5A0* pAllocator;        // 0x10

    ErrorInfo_0000000140A31210 CreateState(Description_140A3B5A0* pDescription, const Parameters_140A3B5A0* pParameters, States_140A3B5A0* pOut, void* pCache);
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

__forceinline State_140A3B5A0::State_140A3B5A0(Factory_140A3B5A0* pFactoryIn, Description_140A3B5A0* pDescriptionIn, const Parameters_140A3B5A0* pParameters)
    : StateBase_140A3B5A0(pFactoryIn->pDevice), pFactory(pFactoryIn), pDescription(pDescriptionIn), tScope((Object_140A3B860*)pDescriptionIn),
      p280(nullptr), p288(nullptr), pViews(nullptr), pInputs(nullptr), pOutputs(nullptr), nViews(0), nInputs(0), nOutputs(0), n2B4(0),
      tBlend(pParameters->tBlend), tQueries(pFactoryIn->pDevice), b4D8(pParameters->b60), b4D9(false), p4E0(pParameters->p68), p4E8(nullptr),
      p4F0(nullptr), p4F8(nullptr), p500(nullptr), p508(nullptr), p510(nullptr), n518(0), p520(nullptr), p528(nullptr), p530(nullptr),
      p538(nullptr), p540(nullptr)
{
}

template <class T>
inline void Delete(Allocator_140A3B5A0* pAllocator, T* p)
{
    if (p)
    {
        ((Destroyable_140A3B5A0*)p)->Destroy(0);
        pAllocator->Free(p);
    }
}

// 0x0000000140A3B5A0
ErrorInfo_0000000140A31210 Factory_140A3B5A0::CreateState(Description_140A3B5A0* pDescription, const Parameters_140A3B5A0* pParameters, States_140A3B5A0* pOut, void* pCache)
{
    if (pDescription->nSize != 0x148)
        return ErrorInfo_0000000140A31210(1, 0, 0);
    State_140A3B5A0* const pState = new (pAllocator->Allocate(sizeof(State_140A3B5A0), 8)) State_140A3B5A0(this, pDescription, pParameters);
    const ErrorInfo_0000000140A31210 tError = pState->sub_0000000140A3C4D0(pDescription, pParameters, pCache);
    if (tError.nKind)
    {
        Delete(pAllocator, pState);
        return tError;
    }
    pOut->pState = pState;
    for (unsigned int i = 0; i < pState->nViews; ++i)
        pOut->apViews[i] = &pState->pViews[i];
    for (unsigned int i = 0; i < pState->nInputs; ++i)
        pOut->apInputs[i] = &pState->pInputs[i];
    for (unsigned int i = 0; i < pState->nOutputs; ++i)
        pOut->apOutputs[i] = &pState->pOutputs[i];
    return ErrorInfo_0000000140A31210(0, 0, 0);
}

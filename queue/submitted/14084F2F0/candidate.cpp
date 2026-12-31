union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct D2Record14092F770Strc;
bool sub_00000001408BDF00(void* pUnused0, D2Record14092F770Strc* pRecord);   // 0x00000001408BDF00
struct Handler_1408BDD90;
struct Node_1408BDD90;
struct Filter_1408BDD90
{
    virtual void Destroy(int nFlags);
    virtual bool Accept(Handler_1408BDD90** ppHandler, Node_1408BDD90** ppNode);
};
extern void* g_000000014166CA60[];   // 0x000000014166CA60
typedef bool (*FilterFunction)(void*, D2Record14092F770Strc*);
struct Callable_14084F2F0
{
    void** pVtbl;                           // 0x00
    FilterFunction pFunction;               // 0x08
};
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A filter held either in place or as a pointer tagged with the low bit.
struct FilterRef_1408BDD90
{
    char aPlace[0x28];                      // 0x00
    unsigned long long& Value() { return *(unsigned long long*)aPlace; }

    FilterRef_1408BDD90(FilterFunction p)
    {
        Callable_14084F2F0* const pCallable = (Callable_14084F2F0*)aPlace;
        pCallable->pFunction = p;
        pCallable->pVtbl = g_000000014166CA60;
    }
    ~FilterRef_1408BDD90()
    {
        Filter_1408BDD90* const p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    bool IsElsewhere() const { return (*(const unsigned char*)aPlace & 1) != 0; }
    Filter_1408BDD90* Get() { return IsElsewhere() ? (Filter_1408BDD90*)(Value() & ~1ull) : (Filter_1408BDD90*)this; }
};
struct Config_14092DA30;
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870
struct Config_14092DA30
{
    void sub_00000001408BD8C0();   // 0x00000001408BD8C0
    // iblis: differs the member function this unit names as a function of its object
    void sub_00000001408BD9A0(void* pView);   // 0x00000001408BD9A0
    void sub_00000001408BDD90(void* pUnused, FilterRef_1408BDD90* pFilter, void* pArg4, void* pArg5) noexcept;   // 0x00000001408BDD90
    // iblis: differs the member function this unit names as a function of its object
};

struct Stats_14084F2F0
{
    int nCount;                             // 0x00
    int nTotal;                             // 0x04
    char _unk0x08[0x50 - 8];
    unsigned long long nTime;               // 0x50
    char _unk0x58[0xE0 - 0x58];
};
extern Stats_14084F2F0 g_0000000141C1C518[];   // 0x0000000141C1C518
// iblis: differs the same 0xE0-byte entries; this unit writes the time at +0x50 and uses the counters at the start
extern unsigned int g_0000000141C1C7A0;   // 0x0000000141C1C7A0

struct View_14084F2F0
{
    char a000[0x180];
};
struct Renderer_14084F2F0
{
    char a0000[0x6740];
    View_14084F2F0 aViews[3];               // 0x6740
    char a6BC0[4];                          // 0x6BC0
    unsigned int nView;                     // 0x6BC4
};
struct RendererRef
{
    Renderer_14084F2F0* p;
};
struct Step_14084F2F0
{
    void* p0;                               // 0x00
    Renderer_14084F2F0* pRenderer;          // 0x08
};

struct Time
{
    unsigned long long n;                   // 0x00
};
inline Time Now() { return { TIME_GetNanoseconds() }; }
inline Time operator-(const Time& a, const Time& b) { return { a.n - b.n }; }
struct Timer
{
    Time tStart;                            // 0x00
    Timer() : tStart(Now()) {}
    unsigned long long Get() const { return (Now() - tStart).n; }
};

// Render step: brings the shared list up to date for the current view, notes the time that took, and runs the handlers of kind 6.
// 0x000000014084F2F0
void sub_000000014084F2F0(Step_14084F2F0* pStep, void* pPass)
{
    const RendererRef tRef = { pStep->pRenderer };
    View_14084F2F0* const pView = &tRef.p->aViews[tRef.p->nView];
    {
        Timer tTimer;
        g_00000001418BE870->sub_00000001408BD8C0();
        g_00000001418BE870->sub_00000001408BD9A0(pView);
        g_0000000141C1C518[g_0000000141C1C7A0].nTime = tTimer.Get();
    }
    FilterRef_1408BDD90 tFilter(sub_00000001408BDF00);
    // nullptr: the callee never reads it, and what the original passes is not known.
    g_00000001418BE870->sub_00000001408BDD90(nullptr, &tFilter, nullptr, pPass);
}

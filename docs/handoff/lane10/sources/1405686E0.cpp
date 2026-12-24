#include <atomic>
#include <new>
#include <xmmintrin.h>

void* sub_00000001406DB100();   // 0x00000001406DB100

struct Record_140568800
{
    char aData[0x70];                       // 0x00
    float aPosition[4];                     // 0x70
    char pad80[0xD0 - 0x80];
};
struct Registry_140568800;
Record_140568800* sub_0000000140568800(Registry_140568800* pRegistry, unsigned int nHandle);   // 0x0000000140568800

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0

struct Handler_1408CEB60
{
    virtual void Destroy(int nFlags);
};

// The callback: two arguments kept for later.
struct Callback_1405686E0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};
extern void* g_0000000141739538[];   // 0x0000000141739538
struct Callable_1405686E0
{
    const void* pVtbl;                      // 0x00
    Callback_1405686E0 tCallback;           // 0x08

    __forceinline Callable_1405686E0(const Callback_1405686E0& t) : pVtbl(g_0000000141739538), tCallback(t) {}
};

struct Function_1408CEB60
{
    unsigned long long nTag;                // 0x00
    void* aStorage[4];                      // 0x08: the inline object

    Function_1408CEB60(const Function_1408CEB60& tOther)
    {
        nTag = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
    }
    __forceinline Function_1408CEB60(const Callback_1405686E0& tCallback)
    {
        new (this) Callable_1405686E0(tCallback);
    }
    __forceinline ~Function_1408CEB60()
    {
        Handler_1408CEB60* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1408CEB60*)(nTag & ~1ULL) : (Handler_1408CEB60*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Vec2_1408CEB60
{
    float a[2];                             // 0x00

    Vec2_1408CEB60(float x, float y) : a{ x, y } {}
};
struct Place_1405686E0
{
    float x;                                // 0x00
    float y;                                // 0x04

    Place_1405686E0(float fX, float fY) : x(fX), y(fY) {}
};
struct Position_1408CEB60
{
    const Vec2_1408CEB60* p;                // 0x00
};
bool sub_00000001408CEB60(Position_1408CEB60 tPosition, Function_1408CEB60 tFunction);   // 0x00000001408CEB60

inline bool Queue_1405686E0(const Place_1405686E0& tPosition, const Function_1408CEB60& tFunction)
{
    return sub_00000001408CEB60(Position_1408CEB60{ (const Vec2_1408CEB60*)&tPosition }, tFunction);
}

struct RefCount_1405686E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};
struct Source_1405686E0
{
    char pad00[0xA8];
    unsigned int nHandle;                   // 0xA8
};
struct SourceRef_1405686E0
{
    Source_1405686E0* p;                    // 0x00
    RefCount_1405686E0* pRep;               // 0x08

    SourceRef_1405686E0(const SourceRef_1405686E0& t);
    __forceinline ~SourceRef_1405686E0()
    {
        RefCount_1405686E0* pOld = pRep;
        if (pOld && pOld->nUses.fetch_sub(1) == 1)
        {
            pOld->Destroy();
            const int nLeft = pOld->nWeaks.fetch_sub(1) - 1;
            if (nLeft == 0)
                pOld->DeleteThis();
        }
    }
};

// Queues a callback with two arguments at the place where the source's record stands.
// 0x00000001405686E0
bool sub_00000001405686E0(void* pSecond, void* pFirst, SourceRef_1405686E0 tSource)
{
    Registry_140568800* pRegistry = (Registry_140568800*)((char*)sub_00000001406DB100() + 0x68);
    Record_140568800* pRecord = sub_0000000140568800(pRegistry, tSource.p->nHandle);
    __m128 v = _mm_loadu_ps(pRecord->aPosition);
    Place_1405686E0 tPosition(v.m128_f32[0], v.m128_f32[2]);
    alignas(16) Callback_1405686E0 tCallback = { pFirst, pSecond };
    return Queue_1405686E0(tPosition, Function_1408CEB60(tCallback));
}

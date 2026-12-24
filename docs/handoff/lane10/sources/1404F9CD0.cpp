#include <atomic>
#include <new>
#include <xmmintrin.h>

void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Record_1404F9DF0
{
    char aData[0x70];                       // 0x00
    float aPosition[4];                     // 0x70
    char pad80[0xD0 - 0x80];
};
struct Registry_1404F9DF0;
Record_1404F9DF0* sub_00000001404F9DF0(Registry_1404F9DF0* pRegistry, unsigned int nHandle);   // 0x00000001404F9DF0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0

struct Handler_14085D660
{
    virtual void Destroy(int nFlags);
};

// The callback: two arguments kept for later.
struct Callback_1404F9CD0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};
extern void* g_000000014164C960[];   // 0x000000014164C960
struct Callable_1404F9CD0
{
    const void* pVtbl;                      // 0x00
    Callback_1404F9CD0 tCallback;           // 0x08

    __forceinline Callable_1404F9CD0(const Callback_1404F9CD0& t) : pVtbl(g_000000014164C960), tCallback(t) {}
};

struct Function_14085D660
{
    unsigned long long nTag;                // 0x00
    void* aStorage[4];                      // 0x08: the inline object

    Function_14085D660(const Function_14085D660& tOther)
    {
        nTag = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
    }
    __forceinline Function_14085D660(const Callback_1404F9CD0& tCallback)
    {
        new (this) Callable_1404F9CD0(tCallback);
    }
    __forceinline ~Function_14085D660()
    {
        Handler_14085D660* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14085D660*)(nTag & ~1ULL) : (Handler_14085D660*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Vec2_14085D660
{
    float a[2];                             // 0x00

    Vec2_14085D660(float x, float y) : a{ x, y } {}
};
struct Place_1404F9CD0
{
    float x;                                // 0x00
    float y;                                // 0x04

    Place_1404F9CD0(float fX, float fY) : x(fX), y(fY) {}
};
struct Position_14085D660
{
    const Vec2_14085D660* p;                // 0x00
};
bool sub_000000014085D660(Position_14085D660 tPosition, Function_14085D660 tFunction);   // 0x000000014085D660

inline bool Queue_1404F9CD0(const Place_1404F9CD0& tPosition, const Function_14085D660& tFunction)
{
    return sub_000000014085D660(Position_14085D660{ (const Vec2_14085D660*)&tPosition }, tFunction);
}

struct RefCount_1404F9CD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};
struct Source_1404F9CD0
{
    char pad00[0xA8];
    unsigned int nHandle;                   // 0xA8
};
struct SourceRef_1404F9CD0
{
    Source_1404F9CD0* p;                    // 0x00
    RefCount_1404F9CD0* pRep;               // 0x08

    SourceRef_1404F9CD0(const SourceRef_1404F9CD0& t);
    __forceinline ~SourceRef_1404F9CD0()
    {
        RefCount_1404F9CD0* pOld = pRep;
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
// 0x00000001404F9CD0
bool sub_00000001404F9CD0(void* pSecond, void* pFirst, SourceRef_1404F9CD0 tSource)
{
    Registry_1404F9DF0* pRegistry = (Registry_1404F9DF0*)((char*)sub_000000014066B4D0() + 0x68);
    Record_1404F9DF0* pRecord = sub_00000001404F9DF0(pRegistry, tSource.p->nHandle);
    __m128 v = _mm_loadu_ps(pRecord->aPosition);
    Place_1404F9CD0 tPosition(v.m128_f32[0], v.m128_f32[2]);
    alignas(16) Callback_1404F9CD0 tCallback = { pFirst, pSecond };
    return Queue_1404F9CD0(tPosition, Function_14085D660(tCallback));
}

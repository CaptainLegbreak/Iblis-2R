// Queues a visit of an entity at the place where another one stands: the callback keeps who asked and who is visited.
#include <emmintrin.h>
#include <intrin.h>
#include <new>
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0
extern void* g_000000014164C960[];   // 0x000000014164C960

struct Handler_14085D660
{
    virtual void Destroy(int nFlags);
};
struct Capture_1404F9CD0
{
    void* pVisited;                         // 0x00
    void* pAsker;                           // 0x08
};
struct Function_14085D660
{
    unsigned long long nTag;                // 0x00
    void* aStorage[4];                      // 0x08: the inline object

    Function_14085D660(Capture_1404F9CD0 t)
    {
        _mm_storeu_ps((float*)aStorage, *(const __m128*)&t);
        nTag = (unsigned long long)g_000000014164C960;
    }
    Function_14085D660(const Function_14085D660& tOther)
    {
        nTag = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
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
    Vec2_14085D660() {}
    float x;                                // 0x00
    float y;                                // 0x04

    Vec2_14085D660(float a, float b) : x(a), y(b) {}
};
struct Position_14085D660
{
    const Vec2_14085D660* p;                // 0x00
};
bool sub_000000014085D660(Position_14085D660 tPosition, Function_14085D660 tFunction);   // 0x000000014085D660

void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Record_1404F9DF0
{
    char pad00[0x70];
    float aPosition[4];                     // 0x70
};
struct Registry_1404F9DF0;
Record_1404F9DF0* sub_00000001404F9DF0(Registry_1404F9DF0* pRegistry, unsigned int nHandle);   // 0x00000001404F9DF0
struct World_1404F9CD0
{
    char pad00[0x68];
    char tRegistry[8];                      // 0x68
};
struct Entity_1404F9CD0
{
    char pad00[0xA8];
    unsigned int nHandle;                   // 0xA8
};
struct RefCount_1404F9CD0
{
    virtual ~RefCount_1404F9CD0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Free();
    volatile long nShared;                  // 0x08
    volatile long nWeak;                    // 0x0C

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nShared, -1) == 1)
        {
            Dispose();
            const long nOld = _InterlockedExchangeAdd(&nWeak, -1);
            if (nOld - 1 == 0)
                Free();
        }
    }
};
struct EntityRef_1404F9CD0
{
    Entity_1404F9CD0* pEntity;              // 0x00
    RefCount_1404F9CD0* pCount;             // 0x08

    __forceinline ~EntityRef_1404F9CD0()
    {
        if (pCount)
            pCount->Release();
    }
};
inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetZ(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xAA)); }
struct Position4 { __m128 v; float X() const { return _mm_cvtss_f32(v); } float Z() const { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xAA)); } };
struct Handle { unsigned int n; };
inline Record_1404F9DF0* Get(World_1404F9CD0* pWorld, unsigned int n) { return sub_00000001404F9DF0((Registry_1404F9DF0*)pWorld->tRegistry, n); }
inline Record_1404F9DF0* Get2(World_1404F9CD0* pWorld, const unsigned int& n) { return sub_00000001404F9DF0((Registry_1404F9DF0*)pWorld->tRegistry, n); }
inline Record_1404F9DF0* Get3(const Entity_1404F9CD0* p) { return sub_00000001404F9DF0((Registry_1404F9DF0*)static_cast<World_1404F9CD0*>(sub_000000014066B4D0())->tRegistry, p->nHandle); }
inline Registry_1404F9DF0* Reg() { return (Registry_1404F9DF0*)static_cast<World_1404F9CD0*>(sub_000000014066B4D0())->tRegistry; }

// 0x00000001404F9CD0
bool sub_00000001404F9CD0(void* pAsker, void* pVisited, EntityRef_1404F9CD0 tEntity)
{
    Registry_1404F9DF0* const pReg = Reg(); const Record_1404F9DF0* const pRecord = sub_00000001404F9DF0(pReg, tEntity.pEntity->nHandle);
    __m128 vPosition = _mm_loadu_ps(pRecord->aPosition);
    Vec2_14085D660 tPlace; tPlace.x = _mm_cvtss_f32(vPosition); vPosition = _mm_shuffle_ps(vPosition, vPosition, 0xAA); tPlace.y = _mm_cvtss_f32(vPosition);
    const Function_14085D660 tVisit(Capture_1404F9CD0{ pVisited, pAsker });
    return sub_000000014085D660(Position_14085D660{ &tPlace }, tVisit);
}

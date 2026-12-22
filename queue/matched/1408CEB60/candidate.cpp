#include <new>
#include <emmintrin.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Handler_1408CEB60
{
    virtual void Destroy(int nFlags);
};

struct Function_1408CEB60
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08: the inline object

    Function_1408CEB60(const Function_1408CEB60& tOther)
    {
        nTag = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
    }
    Function_1408CEB60(Function_1408CEB60&& tOther)
    {
        nTag = 1;
        sub_000000014008F8C0(&nTag, &tOther.nTag);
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
    Vec2_1408CEB60(const Vec2_1408CEB60& t) { _mm_store_sd((double*)a, _mm_load_sd((const double*)t.a)); }   // non-original: copied as one eight-byte value, as the original does
};

struct Entry_1408D2E10
{
    Vec2_1408CEB60 vPos;                    // 0x00
    Function_1408CEB60 tFunction;           // 0x08

    Entry_1408D2E10(const Vec2_1408CEB60& v, const Function_1408CEB60& t) : vPos(v.a[0], v.a[1]) , tFunction(t) {}
    Entry_1408D2E10(Entry_1408D2E10&& tOther) : vPos(tOther.vPos), tFunction(static_cast<Function_1408CEB60&&>(tOther.tFunction)) {}
};

struct Vector_00000001408D2E10
{
    Entry_1408D2E10* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001408D2E10
    __forceinline void PushBack(Entry_1408D2E10&& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (&pData[nSize]) Entry_1408D2E10(static_cast<Entry_1408D2E10&&>(t));
        ++nSize;
    }
};
struct FixedVector_1408CEB60 : Vector_00000001408D2E10
{
    char aStorage[0xC00];                   // 0x18

    bool IsFull() const { return nSize == nCapacity; }
};

extern char g_000000014208E1D0[9288];   // 0x000000014208E1D0
extern int g_0000000141F70410;   // 0x0000000141F70410

// The position, by reference.
struct Position_1408CEB60
{
    const Vec2_1408CEB60* p;                // 0x00
};

// Queues a callback at a position in the current list; does nothing when that list is full.
// 0x00000001408CEB60
bool sub_00000001408CEB60(Position_1408CEB60 tPosition, Function_1408CEB60 tFunction)
{
    const int nList = g_0000000141F70410;
    FixedVector_1408CEB60* const pLists = (FixedVector_1408CEB60*)g_000000014208E1D0;
    if (pLists[nList].nSize == pLists[nList].nCapacity)
        return false;
    FixedVector_1408CEB60& tList = pLists[nList]; tList.PushBack(Entry_1408D2E10(*tPosition.p, tFunction));
    return true;
}

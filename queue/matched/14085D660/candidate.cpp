#include <new>
#include <emmintrin.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Handler_14085D660
{
    virtual void Destroy(int nFlags);
};

struct Function_14085D660
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08: the inline object

    Function_14085D660(const Function_14085D660& tOther)
    {
        nTag = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
    }
    Function_14085D660(Function_14085D660&& tOther)
    {
        nTag = 1;
        sub_000000014007FF80(&nTag, &tOther.nTag);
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
    Vec2_14085D660(const Vec2_14085D660& t) { _mm_store_sd((double*)a, _mm_load_sd((const double*)t.a)); }   // non-original: copied as one eight-byte value, as the original does
};

struct Entry_140861910
{
    Vec2_14085D660 vPos;                    // 0x00
    Function_14085D660 tFunction;           // 0x08

    Entry_140861910(const Vec2_14085D660& v, const Function_14085D660& t) : vPos(v.a[0], v.a[1]) , tFunction(t) {}
    Entry_140861910(Entry_140861910&& tOther) : vPos(tOther.vPos), tFunction(static_cast<Function_14085D660&&>(tOther.tFunction)) {}
};

struct Vector_0000000140861910
{
    Entry_140861910* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000140861910
    __forceinline void PushBack(Entry_140861910&& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (&pData[nSize]) Entry_140861910(static_cast<Entry_140861910&&>(t));
        ++nSize;
    }
};
struct FixedVector_14085D660 : Vector_0000000140861910
{
    char aStorage[0xC00];                   // 0x18

    bool IsFull() const { return nSize == nCapacity; }
};

extern FixedVector_14085D660 g_0000000141F9EBC0;   // 0x0000000141F9EBC0
extern int g_0000000141E81170;   // 0x0000000141E81170

// The position, by reference.
struct Position_14085D660
{
    const Vec2_14085D660* p;                // 0x00
};

// Queues a callback at a position in the current list; does nothing when that list is full.
// 0x000000014085D660
bool sub_000000014085D660(Position_14085D660 tPosition, Function_14085D660 tFunction)
{
    const int nList = g_0000000141E81170;
    FixedVector_14085D660* const pLists = &g_0000000141F9EBC0;
    if (pLists[nList].nSize == pLists[nList].nCapacity)
        return false;
    FixedVector_14085D660& tList = pLists[nList]; tList.PushBack(Entry_140861910(*tPosition.p, tFunction));
    return true;
}

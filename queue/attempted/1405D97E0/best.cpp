#include <emmintrin.h>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunction)());
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Vector3
{
    float x, y, z;
};
inline __m128 ToSimd(const Vector3& v)
{
    return _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&v.x))), _mm_load_ss(&v.z));

}

// Values that lie nStride bytes apart.
template<class T> struct Stream_1405D97E0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int Count() const { return nCount; }
    T& operator[](unsigned int n) const { return *reinterpret_cast<T*>(pData + n * nStride); }
};

extern const __m128 g_0000000141576CF0;   // 0x0000000141576CF0
struct Element_1405AD3F0
{
    __m128 v0;                              // 0x00
    __m128 vPosition;                       // 0x10
    __m128 vUp;                             // 0x20
    float fMagnitude;                       // 0x30
    float fRadius;                          // 0x34
    void* p38;                              // 0x38
    float f40;                              // 0x40
    int n44;                                // 0x44
    unsigned long long nKind;               // 0x48

    __forceinline Element_1405AD3F0() : p38(nullptr), f40(1.0f), n44(0) {}
};
struct GrowArray_1405AD3F0;
Element_1405AD3F0* sub_00000001405AD3F0(GrowArray_1405AD3F0* pArray, const Element_1405AD3F0* pValue);   // 0x00000001405AD3F0

struct LockGuard_1405D97E0
{
    _RTL_SRWLOCK* pLock;
    LockGuard_1405D97E0(_RTL_SRWLOCK& t) : pLock(&t) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_1405D97E0() { ReleaseSRWLockExclusive(pLock); }
};
extern _RTL_SRWLOCK g_0000000141EA9290;   // 0x0000000141EA9290
extern GrowArray_1405AD3F0 g_0000000141EA92A0;   // 0x0000000141EA92A0
void sub_00000001405A6720();   // 0x00000001405A6720
void sub_0000000141527610();   // 0x0000000141527610

struct Physics_1405D97E0
{
    Physics_1405D97E0()
    {
        sub_00000001405A6720();
        atexit(sub_0000000141527610);
    }
    __forceinline bool AddExplosion(const __m128& vPosition, float fRadius, float fMagnitude)
    {
        LockGuard_1405D97E0 tGuard(g_0000000141EA9290);
        Element_1405AD3F0 t;
        t.fRadius = fRadius;
        t.vUp = g_0000000141576CF0;
        t.fMagnitude = fMagnitude;
        t.nKind = 2;
        t.vPosition = vPosition;
        sub_00000001405AD3F0(&g_0000000141EA92A0, &t);
        return true;
    }
};
inline Physics_1405D97E0& GetPhysics()
{
    static Physics_1405D97E0 s_tPhysics;
    return s_tPhysics;
}

// Particle node: an explosion at each source position, with its radius and strength; the positions are passed on.
// 0x00000001405D97E0
void sub_00000001405D97E0(const Stream_1405D97E0<Vector3>& tTo, const Stream_1405D97E0<const Vector3>& tPositions, const Stream_1405D97E0<const float>& tRadii, const Stream_1405D97E0<const float>& tMagnitudes)
{
    for (unsigned int i = 0; i < tPositions.Count(); ++i)
    {
        const Vector3 vPosition = tPositions[i];
        const float fRadius = tRadii[i];
        const float fMagnitude = tMagnitudes[i];
        Physics_1405D97E0& tPhysics = GetPhysics();
        tPhysics.AddExplosion(ToSimd(vPosition), fRadius, fMagnitude);
        tTo[i] = vPosition;
    }
}

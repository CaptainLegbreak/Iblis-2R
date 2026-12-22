// 0x000000014081BDD0  a socket address as text ("address:port" by sub_14081C900) in a new engine string
#include <xmmintrin.h>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_14081BDD0(const T& value) { const T n = value; _ReadWriteBarrier(); return n; }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

extern "C" __declspec(dllimport) unsigned short __stdcall ntohs(unsigned short netshort);

struct SockAddr_14081BDD0
{
    unsigned short nFamily;     // 0x00
    unsigned short nPort;       // 0x02
    unsigned nAddress4;         // 0x04
    unsigned char aAddress6[16];// 0x08
};

// The network address variant: an IPv4 address (kind 1), an IPv6 address (kind 2) or an owned host name (kind 3).
struct Value_14081C560
{
    union
    {
        void* pointer;
        unsigned scalar;
        unsigned long long words[2];
    } payload;
    union
    {
        unsigned long long tag;
        struct
        {
            unsigned kind, padding;
        };
    };

    explicit Value_14081C560(const SockAddr_14081BDD0* pAddr)
    {
        memset(this, 0, sizeof(*this));
        if (pAddr->nFamily != 2)
        {
            if (pAddr->nFamily == 23)
            {
                kind = 2;
                _mm_storeu_ps(reinterpret_cast<float*>(&payload), _mm_loadu_ps(reinterpret_cast<const float*>(pAddr->aAddress6)));
            }
        }
        else
        {
            payload.scalar = pAddr->nAddress4;
            kind = 1;
        }
    }
    ~Value_14081C560()
    {
        if (kind == 3)
        {
            void* pMemory = payload.pointer;
            if (pMemory)
                sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct String_14081BDD0;
char* sub_000000014081C900(char* pBuffer, const Value_14081C560* pValue, unsigned short nPort); // 0x000000014081C900
int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...); // 0x00000001400649E0

inline unsigned short Port_14081BDD0(const SockAddr_14081BDD0* pAddr)
{
    if (pAddr->nFamily == 2 || Load_14081BDD0(pAddr->nFamily) == 23)
        return ntohs(pAddr->nPort);
    return 0;
}

// 0x000000014081BDD0
String_14081BDD0* sub_000000014081BDD0(String_14081BDD0* pOut, void* pUnused, const SockAddr_14081BDD0* pAddr)
{
    char aBuffer[64];
    sub_00000001400649E0(pOut, reinterpret_cast<void*>(0x20), "%s", sub_000000014081C900(aBuffer, &(const Value_14081C560&)Value_14081C560(pAddr), Port_14081BDD0(pAddr)));
    return pOut;
}

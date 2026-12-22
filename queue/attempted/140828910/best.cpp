// 0x0000000140828910  add a component built from a 64-bit key to the entity: push it on the pool's values, tell the
// pool's sparse set and the delegates, and return it
#include <intrin.h>
#include <new>

struct Component_140828910
{
    unsigned long long nKey;            // 0x00
    void* p08 = 0;                      // 0x08
    int n10 = 0;                        // 0x10
    unsigned char b14 = 0;              // 0x14
    unsigned char b15 = 1;              // 0x15
    short n16 = -1;                     // 0x16
    bool b18 = false;                   // 0x18
    int n1C = 0x13;                     // 0x1C
    int n20 = 3;                        // 0x20
    unsigned short nBits24 : 7;         // 0x24
    void* p28 = 0;                      // 0x28
    void* p30 = 0;
    void* p38 = 0;
    void* p40 = 0;
    void* p48 = 0;
    void* p50 = 0;
    void* p58 = 0;
    void* p60 = 0;
    void* p68 = 0;
    void* p70 = 0;
    void* p78 = 0;                      // 0x78
    int n80 = 0;                        // 0x80

    explicit Component_140828910(unsigned long long nValue) : nBits24(0) { nKey = nValue; p30 = 0; p38 = 0; p40 = 0; p48 = 0; p50 = 0; p58 = 0; p60 = 0; p68 = 0; p70 = 0; } 
};

struct Vector_140828DE0
{
    Component_140828910* pFirst;    // 0x00
    Component_140828910* pLast;     // 0x08
    Component_140828910* pEnd;      // 0x10
};

__declspec(noalias) void sub_0000000140836950(Vector_140828DE0* pVector, Component_140828910* pWhere, const unsigned long long* pValue);   // 0x0000000140836950

struct Delegate_140828DE0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Pool_140828DE0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140828DE0 tValues;           // 0x38
    Delegate_140828DE0* pBegin;         // 0x50
    Delegate_140828DE0* pEnd;           // 0x58
};

struct Registry_14053B080
{
    Pool_140828DE0& Assure();   // 0x000000014053B080
};

struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x0000000140828910
Component_140828910* sub_0000000140828910(Registry_14053B080* pRegistry, unsigned int nEntity, const unsigned long long* pValue)
{
    Pool_140828DE0* pPool = &pRegistry->Assure();
    {
        Vector_140828DE0* v = &pPool->tValues;
        if (pPool->tValues.pLast != pPool->tValues.pEnd)
        {
            ::new ((void*)pPool->tValues.pLast) Component_140828910(*pValue);
            ++v->pLast;
        }
        else
            sub_0000000140836950(v, pPool->tValues.pLast, pValue);
    }
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(pPool), nEntity);
    Delegate_140828DE0* pEnd = pPool->pEnd;
    for (Delegate_140828DE0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pFirst[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

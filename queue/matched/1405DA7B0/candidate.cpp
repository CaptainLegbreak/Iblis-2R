// iblis: std:c++17
#include <xmmintrin.h>
#include <intrin.h>
// How much of an object's sound is heard at its place: 1 up to the distance where it starts to fade, less beyond it.
// An object without a place or a distance is heard in full.

// The game's shared_ptr control block.
struct RefCount_1405DA7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) - 1 == 0)
        {
            Destroy();
            const long nOldWeaks = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOldWeaks - 1 == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr_1405DA7B0
{
    void* pObject;                          // 0x00
    RefCount_1405DA7B0* pCount;             // 0x08

    __forceinline void Reset()
    {
        if (pCount)
            pCount->Release();
    }
};

// Names an object to the renderer.
struct ObjectRef_1405DA7B0
{
    const SharedPtr_1405DA7B0* pObject;     // 0x00
};

struct Renderer_1405DA7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual bool GetPosition(ObjectRef_1405DA7B0 tObject, float* pX, float* pY, float* pZ);   // 0x2B0
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual bool GetRange(ObjectRef_1405DA7B0 tObject, float* pNear, float* pFar);            // 0x2D0
};

struct Handle_1405DAED0
{
    Renderer_1405DA7B0* pRenderer;
};

struct Vector3_1405DA680
{
    float fX;
    float fY;
    float fZ;
};

extern Handle_1405DAED0 g_0000000141D39C80;   // 0x0000000141D39C80
extern float g_0000000141D39CC4;   // 0x0000000141D39CC4

inline float SquareRoot(float fValue)
{
    float fRoot;
    _mm_store_ss(&fRoot, _mm_sqrt_ss(_mm_set_ss(fValue)));
    return fRoot;
}

inline float GetLength(const Vector3_1405DA680& v)
{
    return SquareRoot(v.fX * v.fX + v.fY * v.fY + v.fZ * v.fZ);
}

inline float GetFalloff(Vector3_1405DA680 vPosition, float fNear)
{
    const float& fRolloff = g_0000000141D39CC4;
    const float fDistance = GetLength(vPosition);
    if (fNear >= fDistance)
        return 1.0f;
    return fDistance > 0.0f ? fNear / (fDistance > fNear && fRolloff != 1.0f ? (fDistance - fNear) * fRolloff + fNear : fDistance) : 1.0f;
}

// The object is passed by value, so this function drops its reference before each return.
// 0x00000001405DA7B0
float sub_00000001405DA7B0(SharedPtr_1405DA7B0* pObject, float fUnused)
{
    float fX, fY, fZ;
    if (!g_0000000141D39C80.pRenderer->GetPosition(ObjectRef_1405DA7B0{ pObject }, &fX, &fY, &fZ))
    {
        const float fFull = 1.0f;
        pObject->Reset();
        return fFull;
    }
    float fNear, fFar;
    if (!g_0000000141D39C80.pRenderer->GetRange(ObjectRef_1405DA7B0{ pObject }, &fNear, &fFar))
    {
        const float fFull = 1.0f;
        pObject->Reset();
        return fFull;
    }
    Vector3_1405DA680 vPosition;
    vPosition.fX = fX;
    vPosition.fY = fY;
    vPosition.fZ = fZ;
    const float fFalloff = GetFalloff(vPosition, fNear);
    pObject->Reset();
    return fFalloff;
}

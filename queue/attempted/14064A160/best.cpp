#include <intrin.h>
#include <xmmintrin.h>
struct RefCount_14064A160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct Emitter_14064A160;
struct SharedEmitter_14064A160
{
    Emitter_14064A160* p;                   // 0x00
    RefCount_14064A160* pRep;               // 0x08

    __forceinline ~SharedEmitter_14064A160()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            nWeaks -= 1;
            if (!nWeaks)
                pRep->DeleteThis();
        }
    }
};
struct SoundSystem_14064A160
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1A();
    virtual void v1B();
    virtual void v1C();
    virtual void v1D();
    virtual void v1E();
    virtual void v1F();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2A();
    virtual void v2B();
    virtual void v2C();
    virtual void v2D();
    virtual void v2E();
    virtual void v2F();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3A();
    virtual void v3B();
    virtual void v3C();
    virtual void v3D();
    virtual void v3E();
    virtual void v3F();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4A();
    virtual void v4B();
    virtual void v4C();
    virtual void v4D();
    virtual void v4E();
    virtual void v4F();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual bool GetPosition(const SharedEmitter_14064A160& rEmitter, float* pX, float* pY, float* pZ);   // +0x2B0
    virtual void v57(); virtual void v58(); virtual void v59();
    virtual bool GetDistances(const SharedEmitter_14064A160& rEmitter, float* pMin, float* pMax);   // +0x2D0
};
extern SoundSystem_14064A160* g_0000000141E28F00;   // 0x0000000141E28F00
extern float g_0000000141E28F44;   // 0x0000000141E28F44

// The emitter's volume from its distance: full inside its minimum distance, else minimum / (rolled-off) distance.
// 0x000000014064A160
float sub_000000014064A160(SharedEmitter_14064A160 tEmitter)
{
    float fX, fY, fZ;
    float fMin, fMax;
    if (!g_0000000141E28F00->GetPosition(tEmitter, &fX, &fY, &fZ) || !g_0000000141E28F00->GetDistances(tEmitter, &fMin, &fMax))
        return 1.0f;
    float fDistance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fX * fX + fY * fY + fZ * fZ)));
    if (fMin >= fDistance || fDistance <= 0.0f)
        return 1.0f;
    if (fDistance > fMin && g_0000000141E28F44 != 1.0f)
        fDistance = (fDistance - fMin) * g_0000000141E28F44 + fMin;
    return fMin / fDistance;
}


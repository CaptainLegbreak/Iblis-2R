// EnTT basic_registry::emplace<Component>(entity) for a default component: assures the pool, pushes a default
// instance, adds the entity to the sparse set, publishes on_construct and returns the stored component.
extern "C" float __cdecl sinf(float);
extern "C" float __cdecl cosf(float);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Vector_140580220 { void* pBegin; void* pEnd; void* pCapacity; };
struct Pool_140580220
{
    void* pVtbl;                            // 0x00
    Vector_140580220 tSparse;               // 0x08
    Vector_140580220 tPacked;               // 0x20
    Vector_140580220 tDense;                // 0x38
    Vector_140580220 tFirst;                // 0x50  on_construct
    Vector_140580220 tSecond;               // 0x68
    Vector_140580220 tThird;                // 0x80
};
struct Registry_140580220
{
    Vector_140580220 tPools;                // 0x00

    Pool_140580220& Assure();               // 0x0000000140580220
};

struct Shared_140706BE0
{
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual void Release();                 // 0x18
    char unk0x08[4];
    volatile long nRefs;                    // 0x0C
};

struct Ref_140706BE0
{
    Shared_140706BE0* p = nullptr;

    ~Ref_140706BE0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Release();
    }
};

struct Quat_140706BE0
{
    float x, y, z, w;

    Quat_140706BE0(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}

    static Quat_140706BE0 FromAxisAngle(float ax, float ay, float az, float fAngle)
    {
        float fHalf = fAngle * 0.5f;
        float s = sinf(fHalf);
        float vx = ax * s;
        float vy = ay * s;
        float vz = az * s;
        float c = cosf(fHalf);
        return Quat_140706BE0(vx, vy, vz, c);
    }
};

struct Vec3_140706BE0
{
    float x, y, z;
};
extern const Vec3_140706BE0 g_00000001416599D0;   // 0x00000001416599D0  (1, 1, 1)

struct Component_140706BE0
{
    int n00 = 0;                            // 0x00
    Vec3_140706BE0 tScale = g_00000001416599D0;   // 0x04
    void* p10 = nullptr;                    // 0x10
    unsigned long long n18 = 0;             // 0x18
    int n20 = 0;                            // 0x20
    Quat_140706BE0 tRotation = Quat_140706BE0::FromAxisAngle(0.0f, 1.0f, 0.0f, 0.7853982f);   // 0x24
    unsigned int nNameHash = 0x811C9DC5;    // 0x34
    void* p38 = nullptr;                    // 0x38
    int n40 = 0;                            // 0x40
    void* p48 = nullptr;                    // 0x48
    Ref_140706BE0 tRef;                     // 0x50
    int n58 = 0;                            // 0x58
};

void sub_00000001406FC910(Vector_140580220* pDense, Component_140706BE0* pValue);   // 0x00000001406FC910
void sub_00000001405394F0(Pool_140580220* pPool, unsigned int nEntity);   // 0x00000001405394F0

struct Delegate_140706BE0
{
    void (*pfn)(void* pInstance, Registry_140580220* pRegistry, unsigned int nEntity);
    void* pInstance;
};

struct Registry_140706BE0 : Registry_140580220
{
    Component_140706BE0& Emplace(unsigned int nEntity);
};

// 0x0000000140706BE0
Component_140706BE0& Registry_140706BE0::Emplace(unsigned int nEntity)
{
    Pool_140580220& tPool = Assure();
    {
        Component_140706BE0 tValue;
        sub_00000001406FC910(&tPool.tDense, &tValue);
    }
    sub_00000001405394F0(&tPool, nEntity);
    for (Delegate_140706BE0* p = (Delegate_140706BE0*)tPool.tFirst.pBegin, *pEnd = (Delegate_140706BE0*)tPool.tFirst.pEnd; p != pEnd; ++p)
        p->pfn(p->pInstance, this, nEntity);
    unsigned int** ppPages = (unsigned int**)tPool.tSparse.pBegin;
    unsigned int nIndex = ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    return ((Component_140706BE0*)tPool.tDense.pBegin)[nIndex];
}

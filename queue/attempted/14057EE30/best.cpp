#include <intrin.h>

struct Registry_14080BA10;
struct Pool_140175400;
struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
struct Vec3_14057EC10 { float x, y, z; };
struct Vec4_14057EC10
{
    float x, y, z, w;

    Vec4_14057EC10(const Vec3_14057EC10& v, float d) { x = v.x; y = v.y; z = v.z; w = d; }
};
struct Matrix_140B51B50 { __m128 r[4]; };
// The matrix of a position, a rotation and a scale.
Matrix_140B51B50 sub_0000000140B51B50(const Vec4_14057EC10& vPosition, const __m128& qRotation, const __m128& vScale);   // 0x0000000140B51B50
//(Vec4_14057EC10 vPosition, const __m128& qRotation, const __m128& vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }
//(const Vec3_14057EC10& p) { return Compose(Vec4_14057EC10(p, 0.0f), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), _mm_set1_ps(1.0f)); }

struct Attachment_14069B910
{
    Matrix_140B51B50 tLocal;                   // 0x00
    char a40[0x80];
    unsigned int nParent;                      // 0xC0

    void SetParent(Registry_14080BA10* pRegistry, unsigned int nChild, unsigned int nNew);   // 0x000000014069B910
    void SetLocal(const Matrix_140B51B50& t);   // 0x00000001404BA490
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void* sub_000000014080AE50(Instance_14152C930* pOwner, void* pSource, void** ppOut);   // 0x000000014080AE50
// iblis: differs this unit's own types for the same values
unsigned int sub_000000014050DC70(Registry_14080BA10* pRegistry);   // 0x000000014050DC70
// iblis: differs this unit's own types for the same values
Attachment_14069B910* sub_00000001404E5750(Pool_140175400* pPool, Registry_14080BA10* pRegistry, unsigned int nEntity);   // 0x00000001404E5750
// iblis: differs this unit's own types for the same values
struct Model_14080BA10
{
    void* pModel;                               // 0x00
    char pad08[0x18];
    int nLayer;                                 // 0x20
};
Model_14080BA10* sub_000000014058D6E0(Registry_14080BA10* pRegistry, unsigned int nEntity);   // 0x000000014058D6E0
// iblis: differs this unit's own types for the same values

// Creates an entity for a model with its transform and parent; 0x14080BA10, inlined here.
inline unsigned int CreateModelEntity(Instance_14152C930* pOwner, void* pSource, const Matrix_140B51B50& tMatrix, unsigned int nParent, unsigned char nLayer)
{
    Registry_14080BA10* const pRegistry = static_cast<Registry_14080BA10*>(sub_000000014066B4D0());
    void* pOut = nullptr;
    void* const pModel = sub_000000014080AE50(pOwner, pSource, &pOut);
    unsigned int nEntity = 0xFFFFF;
    if (pModel)
    {
    nEntity = sub_000000014050DC70(pRegistry);
    Pool_140175400* const pPool = &reinterpret_cast<Registry_140175400*>(pRegistry)->Assure();
    Attachment_14069B910* const pTransform = sub_00000001404E5750(pPool, pRegistry, nEntity);
    pTransform->SetParent(pRegistry, nEntity, nParent);
    pTransform->SetLocal(tMatrix);
    Model_14080BA10* const p = sub_000000014058D6E0(pRegistry, nEntity);
    p->pModel = pModel;
    p->nLayer = nLayer + 1;
    }
    return nEntity;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Payload_14025E210
{
    char* pData;                               // 0x00
    unsigned long long nSize;                  // 0x08
    unsigned long long nCapacity : 63;         // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0xA0];                        // 0x18

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
    ~Payload_14025E210()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Registry_1400BD800
{
    char pad000[0xC38];
    Payload_14025E210 tModelPath;              // 0xC38
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
struct Matrix_1406F26B0;
extern const Matrix_1406F26B0 g_00000001415C3590;   // 0x00000001415C3590
struct Scene_14057EE30
{
    char pad000[0x140];
    unsigned int nPlayer;                      // 0x140
    void Load();
};
inline unsigned int Create(Instance_14152C930* pInstance)
{
    const Payload_14025E210 tPath(sub_00000001400BD800()->tModelPath);
    return CreateModelEntity(pInstance, tPath.pData, reinterpret_cast<const Matrix_140B51B50&>(g_00000001415C3590), 0xFFFFF, 1);
}
inline void Spawn(Scene_14057EE30* p, Instance_14152C930* pInstance)
{
    const Payload_14025E210 tPath(sub_00000001400BD800()->tModelPath);
    const unsigned int nEntity = CreateModelEntity(pInstance, tPath.pData, reinterpret_cast<const Matrix_140B51B50&>(g_00000001415C3590), 0xFFFFF, 1);
    p->nPlayer = nEntity;
}
inline void Scene_14057EE30::Load() { Instance_14152C930* const pInstance = sub_00000001407EA880(); Spawn(this, pInstance); }
inline void CreateInto(Instance_14152C930* q, void* p, const Matrix_140B51B50& t, unsigned int& nOut) { nOut = CreateModelEntity(q, p, t, 0xFFFFF, 1); }
struct Callback_14057EE30
{
    void* pVtbl;                               // 0x00
    Scene_14057EE30* pScene;                          // 0x08

    void operator()() const;   // 0x000000014057EE30
};

// Creates the model of the player's own look and keeps its entity.
// 0x000000014057EE30
void Callback_14057EE30::operator()() const
{
    pScene->Load();
}

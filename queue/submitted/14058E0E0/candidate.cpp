#include <intrin.h>

struct Registry_14080BA10;
struct Pool_140175400;
struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
struct Vec3_14058E0E0 { float x, y, z; };
struct Vec4_14058E0E0
{
    float x, y, z, w;

    Vec4_14058E0E0(const Vec3_14058E0E0& v, float d) { x = v.x; y = v.y; z = v.z; w = d; }
};
struct Matrix_140B51B50 { __m128 r[4]; };
// The matrix of a position, a rotation and a scale.
Matrix_140B51B50 sub_0000000140B51B50(const Vec4_14058E0E0& vPosition, const __m128& qRotation, const __m128& vScale);   // 0x0000000140B51B50
inline Matrix_140B51B50 Compose(Vec4_14058E0E0 vPosition, const __m128& qRotation, const __m128& vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }
inline Matrix_140B51B50 Translation(const Vec3_14058E0E0& p) { return Compose(Vec4_14058E0E0(p, 0.0f), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), _mm_set1_ps(1.0f)); }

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
    if (!pModel)
        return 0xFFFFF;
    const unsigned int nEntity = sub_000000014050DC70(pRegistry);
    Pool_140175400* const pPool = &reinterpret_cast<Registry_140175400*>(pRegistry)->Assure();
    Attachment_14069B910* const pTransform = sub_00000001404E5750(pPool, pRegistry, nEntity);
    pTransform->SetParent(pRegistry, nEntity, nParent);
    pTransform->SetLocal(tMatrix);
    Model_14080BA10* const p = sub_000000014058D6E0(pRegistry, nEntity);
    p->pModel = pModel;
    p->nLayer = nLayer + 1;
    return nEntity;
}

struct Entry_14058E0E0
{
    void* pModel;                              // 0x00
    char a08[0xB0];
};
struct Table_14058E0E0
{
    char a000[0x4C0];
    Entry_14058E0E0 aEntries[1];               // 0x4C0
};
// What a callback keeps: the table, and which model to put where.
struct Args_14058E0E0
{
    Table_14058E0E0* pTable;                   // 0x00
    void* p08;                                 // 0x08
};
struct Place_14058E0E0
{
    int nEntry;                                // 0x00
    Vec3_14058E0E0 vPosition;                  // 0x04
};
struct Callback_14058E0E0
{
    void* pVtbl;                               // 0x00
    Args_14058E0E0 tArgs;                      // 0x08
    Place_14058E0E0 tPlace;                    // 0x18

    void operator()() const;   // 0x000000014058E0E0
};

inline void SpawnAt(const Table_14058E0E0* pTable, int n, Matrix_140B51B50 m) { Instance_14152C930* const pOwner = sub_00000001407EA880(); CreateModelEntity(pOwner, pTable->aEntries[n].pModel, m, 0xFFFFF, 1); }

// Puts the model down where the callback says.
// 0x000000014058E0E0
void Callback_14058E0E0::operator()() const
{
    const Args_14058E0E0 a = tArgs;
    const Place_14058E0E0 b = tPlace;
    SpawnAt(a.pTable, b.nEntry, Translation(b.vPosition));
}

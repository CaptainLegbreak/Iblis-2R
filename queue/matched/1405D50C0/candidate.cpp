typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);

struct Vec4_1405D50C0
{
    float x, y, z, w;
};

struct Record_1405D50C0
{
    char pad00[0x40];
    Vec4_1405D50C0 tSource;                 // 0x40
    char pad50[0x70 - 0x50];
    Vec4_1405D50C0 tVector;                  // 0x70
    char pad80[0xD0 - 0x80];
};

struct Pool_140175400
{
    char pad00[0x08];
    unsigned int** ppPages;                 // 0x08
    char pad10[0x38 - 0x10];
    Record_1405D50C0* pRecords;             // 0x38
};

struct Object_1405D50C0
{
    char pad00[0xB0];
    Vec4_1405D50C0 tVector;                  // 0xB0
    Vec4_1405D50C0 tValue;                  // 0xC0
    Vec4_1405D50C0 tDefault;                // 0xD0
    char padE0[0x2C8 - 0xE0];
    unsigned int nHandle;                   // 0x2C8
};

void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
__m128 sub_0000000140B519C0(const Vec4_1405D50C0* pSource);   // 0x0000000140B519C0
extern const __m128 g_0000000141576EF0;   // 0x0000000141576EF0

// Looks up the object's record by handle (page in bits 8-19, slot in the low byte), copies its vector at 0x70,
// converts its source vector, and resets the third vector to the default.
// 0x00000001405D50C0
void sub_00000001405D50C0(Object_1405D50C0* pThis)
{
    void* pSource = sub_000000014066B4D0();
    unsigned int nHandle = pThis->nHandle;
    Pool_140175400* pTable = (&((Registry_140175400*)pSource)->Assure());
    unsigned int nSlot = pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF];
    Record_1405D50C0* pRecord = &pTable->pRecords[nSlot];
    pThis->tVector = pRecord->tVector;
    __m128 vValue = sub_0000000140B519C0(&pRecord->tSource);
    _mm_storeu_ps(&pThis->tDefault.x, g_0000000141576EF0);
    _mm_storeu_ps(&pThis->tValue.x, vValue);
}

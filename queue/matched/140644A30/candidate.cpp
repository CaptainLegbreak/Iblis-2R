typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);

struct Vec4_140644A30
{
    float x, y, z, w;
};

struct Record_140644A30
{
    char pad00[0x40];
    Vec4_140644A30 tSource;                 // 0x40
    char pad50[0x70 - 0x50];
    Vec4_140644A30 tVector;                  // 0x70
    char pad80[0xD0 - 0x80];
};

struct Pool_1401B2D50
{
    char pad00[0x08];
    unsigned int** ppPages;                 // 0x08
    char pad10[0x38 - 0x10];
    Record_140644A30* pRecords;             // 0x38
};

struct Object_140644A30
{
    char pad00[0xB0];
    Vec4_140644A30 tVector;                  // 0xB0
    Vec4_140644A30 tValue;                  // 0xC0
    Vec4_140644A30 tDefault;                // 0xD0
    char padE0[0x2C8 - 0xE0];
    unsigned int nHandle;                   // 0x2C8
};

void* sub_00000001406DB100();   // 0x00000001406DB100
struct Registry_1401B2D50
{
    Pool_1401B2D50& Assure();   // 0x00000001401B2D50
};
__m128 sub_0000000140BCBD60(const Vec4_140644A30* pSource);   // 0x0000000140BCBD60
extern const __m128 g_0000000141658C90;   // 0x0000000141658C90

// Looks up the object's record by handle (page in bits 8-19, slot in the low byte), copies its vector at 0x70,
// converts its source vector, and resets the third vector to the default.
// 0x0000000140644A30
void sub_0000000140644A30(Object_140644A30* pThis)
{
    void* pSource = sub_00000001406DB100();
    unsigned int nHandle = pThis->nHandle;
    Pool_1401B2D50* pTable = (&((Registry_1401B2D50*)pSource)->Assure());
    unsigned int nSlot = pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF];
    Record_140644A30* pRecord = &pTable->pRecords[nSlot];
    pThis->tVector = pRecord->tVector;
    __m128 vValue = sub_0000000140BCBD60(&pRecord->tSource);
    _mm_storeu_ps(&pThis->tDefault.x, g_0000000141658C90);
    _mm_storeu_ps(&pThis->tValue.x, vValue);
}

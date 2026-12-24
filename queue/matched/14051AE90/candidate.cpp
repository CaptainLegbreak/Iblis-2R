struct Registry_14051EFB0;

struct Owner_14051AE90
{
    Registry_14051EFB0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_14051AE90
{
    Owner_14051AE90* pOwner;
    void** ppValue;
};

struct Pool_14051EFB0;
struct Registry_14051EFB0
{
    Pool_14051EFB0& Assure();   // 0x000000014051EFB0
};
void sub_000000014054FBB0(void** ppIterator, Capture_14051AE90 tCapture);   // 0x000000014054FBB0

// 0x000000014051AE90
void sub_000000014051AE90(Owner_14051AE90* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->Assure());
    Capture_14051AE90 tCapture = { pOwner, &pValue };
    sub_000000014054FBB0(&pIterator, tCapture);
}

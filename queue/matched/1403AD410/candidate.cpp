struct D2UnitStrc;
struct D2MissileRetargetCapture;
int sub_00000001403AC1B0(D2MissileRetargetCapture* pCapture, D2UnitStrc* pMissile);   // 0x00000001403AC1B0

struct D2MissileRetargetCallback
{
    void* pTable;                           // 0x00
    void* aCapture[3];                      // 0x08
};

// The callback's call: retargets the missile it's given and says whether that worked.
// 0x00000001403AD410
bool sub_00000001403AD410(D2MissileRetargetCallback* pThis, D2UnitStrc* const* ppMissile)
{
    return sub_00000001403AC1B0(reinterpret_cast<D2MissileRetargetCapture*>(pThis->aCapture), *ppMissile) != 0;
}

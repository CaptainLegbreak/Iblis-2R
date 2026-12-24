// 0x00000001400DC790  fills a zeroed request record from two arguments and passes it on for a unit with a mode-dependent type

struct sub_00000001400DC790_Request
{
    int nValue;                     // 0x00
    int nUnused04;                  // 0x04
    int nParam;                     // 0x08
    int nUnused0C;                  // 0x0C
    unsigned long long aRest[5];    // 0x10
};

struct Unit_1400A65D0;

void sub_00000001400D8320(int nType, Unit_1400A65D0* pUnit, void* pRequest, int nFlags);   // 0x00000001400D8320

// 0x00000001400DC790
void sub_00000001400DC790(Unit_1400A65D0* pUnit, int nMode, void* pUnused, int nValue, int nParam)
{
    sub_00000001400DC790_Request tRequest = {};
    tRequest.nParam = nParam;
    tRequest.nValue = nValue;
    sub_00000001400D8320(nMode == 3 ? 0x17 : 1, pUnit, &tRequest, 0);
}

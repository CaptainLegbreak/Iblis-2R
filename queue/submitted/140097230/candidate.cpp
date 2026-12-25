#include <cstdlib>
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct State_140097230
{
    char pad000000[0x6664];
    bool b6664;                             // 0x006664
    char pad006665[0x6689 - 0x6665];
    unsigned char n6689;                    // 0x006689
    unsigned char n668A;                    // 0x00668A
    char pad00668B[0x16089 - 0x668B];
    unsigned char n16089;                   // 0x016089
    char pad01608A[0x129031 - 0x1608A];
    bool bChanged;                          // 0x129031
};
inline State_140097230* GetState_140097230() { return reinterpret_cast<State_140097230*>(sub_00000001407EA880()); }
inline void SetLevel_140097230(State_140097230* pState, unsigned char nLevel)
{
    if (nLevel <= 4)
    {
        pState->n6689 = nLevel;
        if (nLevel != pState->n16089)
        {
            pState->bChanged = true;
            pState->n16089 = nLevel;
        }
    }
}

// Spreads the option's value over the three settings behind it.
// 0x0000000140097230
void sub_0000000140097230(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    SetLevel_140097230(GetState_140097230(), static_cast<unsigned char>(abs(5 - nValue)));
    GetState_140097230()->b6664 = nValue >= 4;
    GetState_140097230()->n668A = static_cast<unsigned char>(nValue - 2);
}

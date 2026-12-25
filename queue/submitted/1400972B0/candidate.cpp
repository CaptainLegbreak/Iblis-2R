#include <cstdlib>
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct State_1400972B0
{
    char pad000000[0x66B8];
    unsigned char n66B8;                    // 0x0066B8
    char pad0066B9[0x6728 - 0x66B9];
    int n6728;                              // 0x006728
    char pad00672C[0x16088 - 0x672C];
    unsigned char n16088;                   // 0x016088
    char pad016089[0x129030 - 0x16089];
    bool bChanged;                          // 0x129030
    char pad129031[0x129090 - 0x129031];
    unsigned char nMode;                    // 0x129090
};
inline State_1400972B0* GetState_1400972B0() { return reinterpret_cast<State_1400972B0*>(sub_00000001407EA880()); }
inline void SetLevel_1400972B0(State_1400972B0* pState, unsigned char nLevel)
{
    if (nLevel <= 4)
    {
        pState->n66B8 = nLevel;
        if (nLevel != pState->n16088)
        {
            pState->bChanged = true;
            pState->n16088 = nLevel;
            if (pState->nMode <= 2)
                pState->bChanged = false;
        }
    }
}

// Spreads the option's value over the settings behind it.
// 0x00000001400972B0
void sub_00000001400972B0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    GetState_1400972B0()->n66B8 = static_cast<unsigned char>(5 - nValue);
    SetLevel_1400972B0(GetState_1400972B0(), static_cast<unsigned char>(abs(5 - nValue)));
    GetState_1400972B0()->n6728 = nValue;
}

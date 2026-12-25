struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Pair_1400971D0
{
    int n0;                                 // 0x00
    int n4;                                 // 0x04
    int n8;                                 // 0x08
};

// Sets the two settings at 0x15050 from the option's value.
// 0x00000001400971D0
void sub_00000001400971D0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    Pair_1400971D0* pPair = reinterpret_cast<Pair_1400971D0*>(reinterpret_cast<char*>(sub_00000001407EA880()) + 0x15050);
    switch (nValue)
    {
    case 2:
        pPair->n0 = 0;
        pPair->n8 = 0;
        break;
    case 3:
        pPair->n0 = 3;
        pPair->n8 = 3;
        break;
    default:
        pPair->n0 = 4;
        pPair->n8 = 3;
        break;
    }
}

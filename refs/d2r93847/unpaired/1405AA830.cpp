// AiBaal.cpp: unit callback; counts the other units whose mode is neither 0 (death) nor 12 (dead).

struct D2UnitStrc;

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60

// 0x00000001405AA830
void sub_00000001405AA830(D2UnitStrc* pUnit, D2UnitStrc* pSelf, int* pCount)
{
    if (pUnit != pSelf)
    {
        const unsigned int nMode = UNITS_GetUnitMode(pUnit);
        if (nMode != 0 && nMode != 12)
        {
            ++*pCount;
        }
    }
}

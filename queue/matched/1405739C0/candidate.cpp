struct Unit_1405739C0
{
    unsigned int nType;             // 0x00
    unsigned int nClass;            // 0x04
    char pad08[4];
    int nMode;                      // 0x0C
    char pad10[0x30];
    void* pSequence;                // 0x40
    char pad48[0x10];
    int nSequenceMode;              // 0x58
};

struct Context_1405739C0
{
    char pad00[0xAC];
    int nFirst;                     // 0xAC
    int nSecond;                    // 0xB0
};

struct Handle_1405739C0
{
    Context_1405739C0* pContext;    // 0x00
};

struct Coords_1405739C0
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

void sub_0000000140293F90(Unit_1405739C0* pUnit, unsigned int* pType, unsigned int* pClass, int* pMode);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes
struct Object_140708590
{
    void Get(int nValue, int* pField);   // 0x0000000140708590
};

// Unless the action is 3 or 5, publishes the value into the context's first field and the unit's mode (its sequence's mode
// while one runs), as 0x140293F90 resolves it, into the second. The fifth and sixth
// parameters are only reused as locals.
// 0x00000001405739C0
void sub_00000001405739C0(void* pUnused, Unit_1405739C0* pUnit, Handle_1405739C0* pHandle, unsigned int nAction, int nMode, unsigned int nType, int nValue)
{
    if (nAction == 3 || nAction == 5)
        return;
    Context_1405739C0* pContext = pHandle->pContext;
    ((Object_140708590*)pContext)->Get(nValue, &pContext->nFirst);
    nType = nAction;
    unsigned int nClass;
    int nCurrent;
    if (!pUnit)
    {
        nClass = 0xFFFFFFFF;
        nCurrent = 0;
    }
    else
    {
        nClass = pUnit->nClass;
        if (pUnit->nType <= 1 && pUnit->pSequence)
            nCurrent = pUnit->nSequenceMode;
        else
        {
            // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
            // that 0x140293F90 never reads and that link-time code generation dropped.
            Coords_1405739C0 tCoords = *reinterpret_cast<Coords_1405739C0*>(&pUnit->nClass);
            nCurrent = tCoords.Get(2);
        }
    }
    nMode = nCurrent;
    sub_0000000140293F90(pUnit, &nType, &nClass, &nMode);
    pContext = pHandle->pContext;
    ((Object_140708590*)pContext)->Get(nMode, &pContext->nSecond);
}

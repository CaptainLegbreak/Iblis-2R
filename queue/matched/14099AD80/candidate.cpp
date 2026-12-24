// Rounds a distance to the super-round grid of the bytecode interpreter.
struct ExecContext_14099AD80
{
    char aPad0[0x2C0];
    long nPeriod;
    long nPhase;
    long nThreshold;
};

// 0x000000014099AD80
long sub_000000014099AD80(ExecContext_14099AD80* pExec, long nDistance, long nCompensation)
{
    long nValue;

    if (nDistance >= 0)
    {
        nValue = (long)((unsigned long)nDistance + (unsigned long)(pExec->nThreshold - pExec->nPhase + nCompensation)) & -pExec->nPeriod;
        nValue += pExec->nPhase;
        if (nValue < 0)
            nValue = pExec->nPhase;
    }
    else
    {
        nValue = -((long)((unsigned long)(pExec->nThreshold - pExec->nPhase) - (unsigned long)nDistance + (unsigned long)nCompensation) & -pExec->nPeriod);
        nValue -= pExec->nPhase;
        if (nValue > 0)
            nValue = -pExec->nPhase;
    }
    return nValue;
}

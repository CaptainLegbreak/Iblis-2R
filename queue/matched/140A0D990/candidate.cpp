// Rounds a distance to the super-round grid of the bytecode interpreter.
struct ExecContext_140A0D990
{
    char aPad0[0x2C0];
    long nPeriod;
    long nPhase;
    long nThreshold;
};

// 0x0000000140A0D990
long sub_0000000140A0D990(ExecContext_140A0D990* pExec, long nDistance, long nCompensation)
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

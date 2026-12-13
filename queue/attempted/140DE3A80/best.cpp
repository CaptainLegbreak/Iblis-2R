// Sets a signed speed as a sign flag, a magnitude and a 32.32 fixed-point step.
struct Mover_140DE3A80
{
    char aPad0[0x1E8];
    long long nStep;
    float fSpeed;
    int nRate;
    char aPad1F8[0x40];
    int bReverse;
};

// 0x0000000140DE3A80
int sub_0000000140DE3A80(Mover_140DE3A80* pMover, float fSpeed)
{
    float fSigned = fSpeed;
    if (0.0f > fSpeed)
        fSpeed = -fSpeed;
    pMover->bReverse = 0.0f > fSigned;
    pMover->fSpeed = fSpeed;
    pMover->nStep = (long long)(fSpeed / (float)pMover->nRate * 4294967296.0f);
    return 0;
}

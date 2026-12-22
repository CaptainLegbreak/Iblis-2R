// 93847: 0x000000014043AC90 (no function here; every other marker is this build's)
void SKILLS_AdvanceFrameCounter(int nFrame, int nSpeed, int* pCounter)
{
    while (*pCounter < nFrame << 8)
        *pCounter += nSpeed;
}

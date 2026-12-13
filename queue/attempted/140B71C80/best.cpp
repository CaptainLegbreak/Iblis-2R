extern "C" void _mm_mfence(void);
#pragma intrinsic(_mm_mfence)

// Stores the low 40 bits of nValue big-endian, last byte first.
inline void WriteBigEndian40(unsigned char* pOut, unsigned long long nValue)
{
    for (int i = 4; i >= 0; --i)
    {
        pOut[i] = static_cast<unsigned char>(nValue);
        nValue >>= 8;
    }
}

struct Recorder_140B71C80
{
    int nState;                                 // 0x0000: 2 while a pair is pending, 1 once it is stored
    char unk0x0004[4];
    unsigned int nIndex;                        // 0x0008
    char unk0x000C[4];
    unsigned long long nPendingB;               // 0x0010
    unsigned long long nPendingA;               // 0x0018
    unsigned char aA[1090][5];                  // 0x0020, 40-bit big-endian values
    unsigned char aB[1090][5];                  // 0x156A, 40-bit big-endian values
};

// Commits the pending pair into slot nIndex of both tables, then marks the recorder as stored.
// 0x0000000140B71C80
void sub_0000000140B71C80(Recorder_140B71C80* pRecorder)
{
    if (pRecorder->nState != 2)
        return;
    WriteBigEndian40(pRecorder->aB[pRecorder->nIndex], pRecorder->nPendingB);
    WriteBigEndian40(pRecorder->aA[pRecorder->nIndex], pRecorder->nPendingA);
    _mm_mfence();
    pRecorder->nState = 1;
    _mm_mfence();
}

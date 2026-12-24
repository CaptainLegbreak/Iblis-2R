struct Stage_1407B2DD0
{
    virtual void Slot0();
    virtual int Process(int* pValue);
};

struct Holder_1407B2DD0
{
    unsigned long long nStorage;

    Stage_1407B2DD0* Get()
    {
        unsigned long long* pStorage = &nStorage;
        if (*(unsigned char*)pStorage & 1)
            pStorage = (unsigned long long*)(*pStorage & ~1ull);
        return (Stage_1407B2DD0*)pStorage;
    }
};

struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the result of the last stage is returned here
bool sub_000000014075BA50(const char* szName, char* szBuffer, unsigned int nBufferSize);   // 0x000000014075BA50

struct Pipe_1407B2DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int GetValue();
    bool bText;                                     // 0x08
    char aUnk09[7];
    unsigned char szText[0x38];                     // 0x10
    void* pSource;                                  // 0x48
    char aUnk50[0x118 - 0x50];
    Holder_1407B2DD0 second;                        // 0x118
};

// Reports whether the pipe's stored value no longer matches its source: text pipes compare the stored text with
// the source's, others run the value through the last stage and compare it with a full run.
// 0x00000001407B2DD0
bool sub_00000001407B2DD0(Pipe_1407B2DD0* pThis)
{
    if (!pThis->bText)
    {
        int nValue = pThis->GetValue();
        int nResult = pThis->second.Get()->Process(&nValue);
        return nResult != sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(pThis));
    }
    unsigned char aBuffer[32] = {};
    sub_000000014075BA50((const char*)pThis->pSource, (char*)aBuffer, 32);
    const unsigned char* pA = aBuffer;
    const unsigned char* pB = pThis->szText;
    int nA = *pA++;
    int nB = *pB++;
    while (nA)
    {
        if (nA != nB)
            break;
        nA = *pA++;
        nB = *pB++;
    }
    return nA != nB;
}

struct Stage_140823EF0
{
    virtual void Slot0();
    virtual int Process(int* pValue);
};

struct Holder_140823EF0
{
    unsigned long long nStorage;

    Stage_140823EF0* Get()
    {
        unsigned long long* pStorage = &nStorage;
        if (*(unsigned char*)pStorage & 1)
            pStorage = (unsigned long long*)(*pStorage & ~1ull);
        return (Stage_140823EF0*)pStorage;
    }
};

struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the result of the last stage is returned here
bool sub_00000001407CC970(const char* szName, char* szBuffer, unsigned int nBufferSize);   // 0x00000001407CC970

struct Pipe_140823EF0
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
    Holder_140823EF0 second;                        // 0x118
};

// Reports whether the pipe's stored value no longer matches its source: text pipes compare the stored text with
// the source's, others run the value through the last stage and compare it with a full run.
// 0x0000000140823EF0
bool sub_0000000140823EF0(Pipe_140823EF0* pThis)
{
    if (!pThis->bText)
    {
        int nValue = pThis->GetValue();
        int nResult = pThis->second.Get()->Process(&nValue);
        return nResult != sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(pThis));
    }
    unsigned char aBuffer[32] = {};
    sub_00000001407CC970((const char*)pThis->pSource, (char*)aBuffer, 32);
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

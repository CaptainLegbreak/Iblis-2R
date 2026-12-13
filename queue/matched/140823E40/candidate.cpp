struct sub_0000000140823E40_Stage
{
    virtual void Slot0();
    virtual int Process(int* pValue);
};

struct sub_0000000140823E40_Holder
{
    unsigned long long nStorage;

    sub_0000000140823E40_Stage* Get()
    {
        unsigned long long* pStorage = &nStorage;
        if (*(unsigned char*)pStorage & 1)
            pStorage = (unsigned long long*)(*pStorage & ~1ull);
        return (sub_0000000140823E40_Stage*)pStorage;
    }
};

struct sub_0000000140823E40_Pipe
{
    unsigned char pad0[0xC];
    int nInput;
    unsigned char pad10[0xB8];
    sub_0000000140823E40_Holder first;
    unsigned char padD0[0x48];
    sub_0000000140823E40_Holder second;
};

// 0x0000000140823E40
void sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe)
{
    int nInput = pPipe->nInput;
    sub_0000000140823E40_Holder* pSecond = &pPipe->second;
    int nOutput = pPipe->first.Get()->Process(&nInput);
    pSecond->Get()->Process(&nOutput);
}

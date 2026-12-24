struct sub_00000001407B2D20_Stage
{
    virtual void Slot0();
    virtual int Process(int* pValue);
};

struct sub_00000001407B2D20_Holder
{
    unsigned long long nStorage;

    sub_00000001407B2D20_Stage* Get()
    {
        unsigned long long* pStorage = &nStorage;
        if (*(unsigned char*)pStorage & 1)
            pStorage = (unsigned long long*)(*pStorage & ~1ull);
        return (sub_00000001407B2D20_Stage*)pStorage;
    }
};

struct sub_00000001407B2D20_Pipe
{
    unsigned char pad0[0xC];
    int nInput;
    unsigned char pad10[0xB8];
    sub_00000001407B2D20_Holder first;
    unsigned char padD0[0x48];
    sub_00000001407B2D20_Holder second;
};

// 0x00000001407B2D20
void sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe)
{
    int nInput = pPipe->nInput;
    sub_00000001407B2D20_Holder* pSecond = &pPipe->second;
    int nOutput = pPipe->first.Get()->Process(&nInput);
    pSecond->Get()->Process(&nOutput);
}

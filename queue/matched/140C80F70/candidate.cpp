class sub_0000000140C80F70_Callable
{
public:
    virtual void vfunc0();
    virtual void Invoke(int* pValue, unsigned char* pFlag);   // +0x08
};

struct sub_0000000140C80F70_Owner
{
    void* pUnk00;
    unsigned char nFlag;                    // 0x08
    char aUnk09[7];
    unsigned long long nStorage;            // 0x10
};

// 0x0000000140C80F70
void sub_0000000140C80F70(sub_0000000140C80F70_Owner* pThis, int* pValue)
{
    int nValue = *pValue;
    if (nValue == 0 && pThis->nFlag == 0)
        nValue = 0x1FE;
    unsigned char nFlag = pThis->nFlag;
    int nArg = nValue;
    unsigned long long* pStorage = &pThis->nStorage;
    if (*reinterpret_cast<unsigned char*>(pStorage) & 1)
        pStorage = reinterpret_cast<unsigned long long*>(*pStorage & ~1ull);
    sub_0000000140C80F70_Callable* pCallable = reinterpret_cast<sub_0000000140C80F70_Callable*>(pStorage);
    pCallable->Invoke(&nArg, &nFlag);
}

class sub_000000014098F440_Sink
{
public:
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15();
    virtual void vfunc16(); virtual void vfunc17(); virtual void vfunc18(); virtual void vfunc19();
    virtual void vfunc20(); virtual void vfunc21(); virtual void vfunc22(); virtual void vfunc23();
    virtual void vfunc24(); virtual void vfunc25(); virtual void vfunc26(); virtual void vfunc27();
    virtual void vfunc28(); virtual void vfunc29(); virtual void vfunc30(); virtual void vfunc31();
    virtual void vfunc32(); virtual void vfunc33(); virtual void vfunc34(); virtual void vfunc35();
    virtual void vfunc36(); virtual void vfunc37(); virtual void vfunc38(); virtual void vfunc39();
    virtual void vfunc40(); virtual void vfunc41();
    virtual void Emit(void* pSource, unsigned char nKind, bool bFlag, int nValue);   // +0x150
};

struct sub_000000014098F440_Host
{
    char aUnk00[0x20];
    sub_000000014098F440_Sink tSink;        // 0x20
};

struct sub_000000014098F440_Entry
{
    void* pUnk00;
    sub_000000014098F440_Host* pHost;       // 0x08
};

struct sub_000000014098F440_Limits
{
    char aUnk00[0x10C];
    unsigned int nMax;                      // 0x10C
};

struct sub_000000014098F440_Data
{
    char aUnk00[0x418];
    void* pSource;                          // 0x418
};

struct sub_000000014098F440_State
{
    void* pUnk00;
    unsigned int nCount;                    // 0x08
    int nValue;                             // 0x0C
    sub_000000014098F440_Limits* pLimits;   // 0x10
    sub_000000014098F440_Data* pData;       // 0x18
};

// 0x000000014098F440
void sub_000000014098F440(sub_000000014098F440_State* pThis, sub_000000014098F440_Entry** ppEntry)
{
    if (pThis->nCount < pThis->pLimits->nMax)
        (*ppEntry)->pHost->tSink.Emit(pThis->pData->pSource, 9, true, pThis->nValue);
}

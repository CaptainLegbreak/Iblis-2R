// Asks the source for the value of a key, clearing its pending flag first; writes the value (0 on failure) when asked.
struct sub_000000014064AD90_Source
{
    virtual void Slot0();
    virtual bool Read(void* pKey, unsigned long long* pnValue);

    char unk0x08[0x128];   // +0x008
    bool bPending;         // +0x130
};

struct sub_000000014064AD90_Reader
{
    sub_000000014064AD90_Source* pSource;   // +0x00
};

// 0x000000014064AD90
void sub_000000014064AD90(sub_000000014064AD90_Reader* pReader, void* pKey, unsigned int nDefault, int* pnValue)
{
    sub_000000014064AD90_Source* pSource = pReader->pSource;
    unsigned long long nValue = nDefault;
    pSource->bPending = false;
    unsigned long long nResult = pSource->Read(pKey, &nValue) ? nValue : 0;
    if (pnValue)
        *pnValue = (int)nResult;
}

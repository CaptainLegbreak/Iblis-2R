extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct TextData_140800040
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int nPad0C;
    int nCapacity;                          // 0x10: negative when the characters live on the heap
    char unk14[0x0C];
    char aInline[0x08];                     // 0x20: the characters, or the heap pointer to them

    char* Chars()
    {
        char* sz = aInline;
        if (nCapacity < 0)
            sz = *(char**)sz;
        return sz;
    }
};

struct Text_140800040;
void sub_00000001407E4FE0(Text_140800040* pText);   // 0x00000001407E4FE0
void sub_00000001407E4C80(Text_140800040* pText);   // 0x00000001407E4C80
void sub_00000001407F01C0(const char* sz);         // 0x00000001407F01C0

struct Text_140800040
{
    TextData_140800040* p;

    Text_140800040(const Text_140800040& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~Text_140800040()
    {
        TextData_140800040* pData = p;
        if (pData && _InterlockedExchangeAdd(&pData->nRefs, -1) == 1)
        {
            pData->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    const char* Data() const { return p ? p->Chars() : 0; }
    bool IsEmpty() const
    {
        if (!p)
            return true;
        const char* sz = p->Chars();
        return !sz || !*sz;
    }
    char* MutableData()
    {
        if (!p)
            return 0;
        sub_00000001407E4FE0(this);
        return p->Chars();
    }
};

struct Result_140800040
{
    void* p;
};

struct Lookup_140800040
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual Result_140800040 Find(const Text_140800040& tName, void* pContext);   // 0xB0

    Result_140800040 FindNormalized(const Text_140800040& tName, void* pContext);
};

// 0x0000000140800040
Result_140800040 Lookup_140800040::FindNormalized(const Text_140800040& tName, void* pContext)
{
    Text_140800040 tKey(tName);
    if (!tKey.IsEmpty())
    {
        sub_00000001407F01C0(tKey.MutableData());
        sub_00000001407E4C80(&tKey);
    }
    return Find(tKey, pContext);
}

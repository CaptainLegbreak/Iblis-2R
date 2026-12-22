struct IReleased_140A5ED40
{
    virtual void QueryInterface() = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct IPool_140A5ED40
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Free(void* pObject) = 0;
};

extern const char g_000000014176A398[];   // 0x000000014176A398

// Releases a COM reference and clears it.
inline void SafeRelease(IReleased_140A5ED40*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

struct Resources_140A5ED40
{
    IReleased_140A5ED40* p00;
    IReleased_140A5ED40* p08;
    IReleased_140A5ED40* p10;
    IReleased_140A5ED40* p18;
    void* p20;
    IReleased_140A5ED40* p28;
    IReleased_140A5ED40* p30;
    IReleased_140A5ED40* p38;
    IReleased_140A5ED40* p40;
    IReleased_140A5ED40* p48;
    IReleased_140A5ED40* p50;
    IReleased_140A5ED40* p58;
    IReleased_140A5ED40* p60;
    IReleased_140A5ED40* p68;
    IPool_140A5ED40* pPool;                // 0x70
    const char* sz78;                      // 0x78
    const char* sz80;                      // 0x80

    void sub_0000000140A5ED40();
};

// Releases every device object, returns the memory at +0x20 to its pool and resets the two names.
// 0x0000000140A5ED40
void Resources_140A5ED40::sub_0000000140A5ED40()
{
    SafeRelease(p28);
    SafeRelease(p00);
    SafeRelease(p08);
    SafeRelease(p10);
    SafeRelease(p18);
    SafeRelease(p30);
    SafeRelease(p38);
    SafeRelease(p40);
    SafeRelease(p48);
    SafeRelease(p50);
    SafeRelease(p58);
    SafeRelease(p60);
    SafeRelease(p68);
    pPool->Free(p20);
    sz80 = g_000000014176A398;
    sz78 = g_000000014176A398;
}

struct IReleased_1409EC000
{
    virtual void QueryInterface() = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct IPool_1409EC000
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Free(void* pObject) = 0;
};

extern char g_000000014167D168[];   // 0x000000014167D168

// Releases a COM reference and clears it.
inline void SafeRelease(IReleased_1409EC000*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

struct Resources_1409EC000
{
    IReleased_1409EC000* p00;
    IReleased_1409EC000* p08;
    IReleased_1409EC000* p10;
    IReleased_1409EC000* p18;
    void* p20;
    IReleased_1409EC000* p28;
    IReleased_1409EC000* p30;
    IReleased_1409EC000* p38;
    IReleased_1409EC000* p40;
    IReleased_1409EC000* p48;
    IReleased_1409EC000* p50;
    IReleased_1409EC000* p58;
    IReleased_1409EC000* p60;
    IReleased_1409EC000* p68;
    IPool_1409EC000* pPool;                // 0x70
    const char* sz78;                      // 0x78
    const char* sz80;                      // 0x80

    void sub_00000001409EC000();
};

// Releases every device object, returns the memory at +0x20 to its pool and resets the two names.
// 0x00000001409EC000
void Resources_1409EC000::sub_00000001409EC000()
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
    sz80 = g_000000014167D168;
    sz78 = g_000000014167D168;
}

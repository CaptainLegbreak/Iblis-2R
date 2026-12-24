// Destructor body: resets a wide string and a narrow string member to empty, then deletes the object a held interface hands back.

void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0
extern const char g_000000014170B088[];   // 0x000000014170B088

struct Deletable_1412A7FB0
{
    virtual void Destroy(int bFree) = 0;
};

struct Holder_1412A7FB0
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual Deletable_1412A7FB0* Release() = 0;
};

struct Text_1412A7FB0
{
    union
    {
        char* pData;
        char aBuffer[16];
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
    void Tidy()
    {
        if (nCapacity >= 0x10)
            sub_0000000140752EC0(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

struct WideText_1412A7FB0
{
    union
    {
        wchar_t* pData;
        wchar_t aBuffer[8];
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
    void Tidy()
    {
        if (nCapacity >= 8)
            sub_0000000140752EC0(pData, nCapacity * 2 + 2);
        nCapacity = 7;
        nSize = 0;
        aBuffer[0] = 0;
    }
};

struct Object_1412A7FB0
{
    const void* pVtable;
    char unk0x08[0x10];
    Holder_1412A7FB0* pHolder;
    Text_1412A7FB0 tText;
    WideText_1412A7FB0 tWide;
};

// 0x00000001412A7FB0
void sub_00000001412A7FB0(void* pObject)
{
    Object_1412A7FB0* pThis = (Object_1412A7FB0*)pObject;
    pThis->pVtable = g_000000014170B088;
    pThis->tWide.Tidy();
    pThis->tText.Tidy();
    if (pThis->pHolder)
    {
        Deletable_1412A7FB0* pItem = pThis->pHolder->Release();
        if (pItem)
            pItem->Destroy(1);
    }
}

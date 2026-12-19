// Destructor body: resets a wide string and a narrow string member to empty, then deletes the object a held interface hands back.

void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90
extern const char g_00000001417F86D0[];   // 0x00000001417F86D0

struct Deletable_14132E560
{
    virtual void Destroy(int bFree) = 0;
};

struct Holder_14132E560
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual Deletable_14132E560* Release() = 0;
};

struct Text_14132E560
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
            sub_00000001407C3A90(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

struct WideText_14132E560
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
            sub_00000001407C3A90(pData, nCapacity * 2 + 2);
        nCapacity = 7;
        nSize = 0;
        aBuffer[0] = 0;
    }
};

struct Object_14132E560
{
    const void* pVtable;
    char unk0x08[0x10];
    Holder_14132E560* pHolder;
    Text_14132E560 tText;
    WideText_14132E560 tWide;
};

// 0x000000014132E560
void sub_000000014132E560(void* pObject)
{
    Object_14132E560* pThis = (Object_14132E560*)pObject;
    pThis->pVtable = g_00000001417F86D0;
    pThis->tWide.Tidy();
    pThis->tText.Tidy();
    if (pThis->pHolder)
    {
        Deletable_14132E560* pItem = pThis->pHolder->Release();
        if (pItem)
            pItem->Destroy(1);
    }
}

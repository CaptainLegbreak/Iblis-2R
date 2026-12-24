struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD840)(void*);
extern FreeHook_1406FD840 g_0000000141E09438;   // 0x0000000141E09438

inline void FreeMemory_1407282A0(void* pMemory)
{
    FreeHook_1406FD840 pfnFree = g_0000000141E09438;
    if (pfnFree)
        pfnFree(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct __declspec(align(16)) Rect_1407282A0
{
    int aValues[4];
};

extern const Rect_1407282A0 g_0000000141578640;   // 0x0000000141578640

struct Buffer_1407282A0
{
    void* pData;    // 0x00
};

struct State_1407282A0
{
    void* pData;                    // 0x000
    void* pData08;                  // 0x008
    int nCount10;                   // 0x010
    void* pData18;                  // 0x018
    void* pData20;                  // 0x020
    int nCount28;                   // 0x028
    void* pData30;                  // 0x030
    void* pData38;                  // 0x038
    int nCount40;                   // 0x040
    void* pData48;                  // 0x048
    void* aFirst[128];              // 0x050
    int nCount450;                  // 0x450
    void* aSecond[128];             // 0x458
    void* aThird[128];              // 0x858
    int nCountC58;                  // 0xC58
    void* pDataC60;                 // 0xC60
    void* pDataC68;                 // 0xC68
    void* pDataC70;                 // 0xC70
    Buffer_1407282A0* pBuffer;      // 0xC78
    Rect_1407282A0 tFirstRect;      // 0xC80
    Rect_1407282A0 tSecondRect;     // 0xC90
    int nSelected;                  // 0xCA0
    int aValues[6];                 // 0xCA4
};

// Frees the state's memory and puts every field back to its empty value.
// 0x00000001407282A0
void sub_00000001407282A0(State_1407282A0* pState)
{
    if (pState->pData)
    {
        FreeMemory_1407282A0(pState->pData);
        pState->pData = nullptr;
    }
    pState->pData08 = nullptr;
    pState->nCount10 = 0;
    pState->pData18 = nullptr;
    pState->pData20 = nullptr;
    pState->nCount28 = 0;
    pState->pData30 = nullptr;
    pState->pData38 = nullptr;
    pState->nCount40 = 0;
    pState->pData48 = nullptr;
    for (int i = 0; i < 128; ++i)
    {
        pState->aFirst[i] = nullptr;
        pState->aSecond[i] = nullptr;
        pState->aThird[i] = nullptr;
    }
    Buffer_1407282A0* pBuffer = pState->pBuffer;
    pState->nCount450 = 0;
    pState->nCountC58 = 0;
    pState->pDataC60 = nullptr;
    pState->pDataC68 = nullptr;
    pState->pDataC70 = nullptr;
    pState->aValues[0] = 0;
    pState->aValues[1] = 0;
    pState->tFirstRect = g_0000000141578640;
    pState->aValues[2] = 0;
    pState->aValues[3] = 0;
    pState->aValues[4] = 0;
    pState->aValues[5] = 0;
    pState->tSecondRect = g_0000000141578640;
    pState->nSelected = -1;
    if (pBuffer)
    {
        void* pData = pBuffer->pData;
        FreeMemory_1407282A0(pData);
        FreeMemory_1407282A0(pState->pBuffer);
        pState->pBuffer = nullptr;
    }
}

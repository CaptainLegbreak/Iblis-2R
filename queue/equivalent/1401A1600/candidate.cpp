using U64 = unsigned long long;
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Message_1401A1600
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    Message_1401A1600(unsigned long long nTargetIn, unsigned long long nEventIn, const void* pSource, unsigned long long nSize)
    {
        pData = nullptr;
        nTarget = nTargetIn;
        nEvent = nEventIn;
        bFlag = false;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), pSource, nSize);
    }
    ~Message_1401A1600()
    {
        if (pData)
            (&g_0000000141998D18)->Free(pData);
    }
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_1401A1600& tMessage);
    char aUnknown008[0xB8 - 0x08];
    bool pending;                           // 0xB8
};
static UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern unsigned int g_0000000141DEBB28;   // 0x0000000141DEBB28

#pragma pack(push, 1)
struct Binding { unsigned int action; unsigned short key; unsigned int type; };
#pragma pack(pop)
struct Input_1401A1600
{
    char prefix[16];                        // 0x00
    unsigned int key;                       // 0x10
    char gap14[4];
    bool down;                              // 0x18
    bool repeat;                            // 0x19
    char gap1A[0x38 - 0x1A];
};
extern Binding g_00000001418F87D0[138];   // 0x00000001418F87D0
bool sub_000000014012A190(const Binding* pBinding, const Input_1401A1600* pInput, unsigned short nModifiers);   // 0x000000014012A190
bool sub_000000014012A330(const unsigned int* pKey, void* pInput, bool bManual);   // 0x000000014012A330

struct ControllerAction_1401A1600
{
    void* pVtbl;                            // 0x00
    Input_1401A1600 tInput;                 // 0x08
    char aUnknown40[0x4A - 0x40];
    bool bActive;                           // 0x4A
};

inline bool IsPending()
{
    return g_0000000141E076A8 && g_0000000141E076A8->pending;
}
inline void PostInput(unsigned long long nEvent, const void* pSource, unsigned long long nSize)
{
    Message_1401A1600 tMessage(HashName("InputMessage"), nEvent, pSource, nSize);
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(tMessage);
}
inline void PressMatching(Input_1401A1600* pInput)
{
    for (int i = 0; i < 138; ++i)
    {
        if (sub_000000014012A190(&g_00000001418F87D0[i], pInput, 0))
        {
            sub_000000014012A330(&g_00000001418F87D0[i].action, pInput, true);
            return;
        }
    }
}

// Begins a controller action: posts the input message with the input record, sets the active flag, then (when the UI
// has not taken the input and outside mode 0) presses the first binding that matches the input.
// 0x00000001401A1600
void sub_00000001401A1600(ControllerAction_1401A1600* pAction)
{
    PostInput(HashName("ControllerActionBegin"), &pAction->tInput, sizeof(pAction->tInput));
    pAction->bActive = true;
    if (!IsPending() && g_0000000141DEBB28 != 0)
        PressMatching(&pAction->tInput);
}

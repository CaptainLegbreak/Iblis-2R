extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_140691340
{
    unsigned long long nAction;     // 0x00
    unsigned long long nTarget;     // 0x08
    void* pData;                    // 0x10
    bool bFlag;                     // 0x18
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_140691340* pMessage);

    char unk08[0xB0];
    bool pending;                   // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_140691340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1406577E0)
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// The mouse event the handler is given: 0x38 bytes, the cursor position at +4.
struct MouseEvent_140653840
{
    int unknown;                    // 0x00
    int x;                          // 0x04
    int y;                          // 0x08
    char unk0C[0x2C];
};

extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EF690C;   // 0x0000000141EF690C
void sub_000000014015F160(int, int);   // 0x000000014015F160

// The right mouse button came up: moves the cursor there and, while the UI takes input, posts the event to
// InputMessage as RightMouseButtonUp. Returns the UI's pending flag.
// 0x0000000140653840
bool sub_0000000140653840(const MouseEvent_140653840* pEvent)
{
    int y = pEvent->y;
    int x = pEvent->x;
    g_0000000141EDADCC = true;
    sub_000000014015F160(x, y);
    if (!g_0000000141EF690C)
        return false;

    Message_140691340 tMessage;
    unsigned long long nTarget = HashName("RightMouseButtonUp");
    unsigned long long nAction = HashName("InputMessage");
    tMessage.pData = nullptr;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    tMessage.bFlag = false;
    sub_00000001406577E0((Buffer_1406577E0*)&tMessage, pEvent, sizeof(MouseEvent_140653840));
    if (g_0000000141EF6910)
        g_0000000141EF6910->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_140691340*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
    if (g_0000000141EF6910)
        return g_0000000141EF6910->pending;
    return false;
}

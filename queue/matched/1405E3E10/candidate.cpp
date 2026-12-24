extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_1406217B0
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
    virtual void Post(Message_1406217B0* pMessage);

    char unk08[0xB0];
    bool pending;                   // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Allocator_1406217B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1405E7EA0)
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// The mouse event the handler is given: 0x38 bytes, the cursor position at +4.
struct MouseEvent_1405E3E10
{
    int unknown;                    // 0x00
    int x;                          // 0x04
    int y;                          // 0x08
    char unk0C[0x2C];
};

extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141E076A4;   // 0x0000000141E076A4
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
inline int CLIENT_GetInputMode() { return g_0000000141DEBBA8; }
void sub_00000001400915E0();   // 0x00000001400915E0
void sub_00000001405E3A20(int nX, int nY, bool bLeft);   // 0x00000001405E3A20
void sub_0000000140133C20(int, int);   // 0x0000000140133C20

// The right mouse button went down: moves the cursor there, posts the event to InputMessage as RightMouseButtonDown,
// remembers whether the UI took it and passes the press on.
// 0x00000001405E3E10
bool sub_00000001405E3E10(const MouseEvent_1405E3E10* pEvent)
{
    int y = pEvent->y;
    int x = pEvent->x;
    g_0000000141DEBB2C = true;
    sub_0000000140133C20(x, y);
    if (CLIENT_GetInputMode() == 5)
    {
        sub_00000001400915E0();
        return true;
    }

    Message_1406217B0 tMessage;
    unsigned long long nTarget = HashName("RightMouseButtonDown");
    unsigned long long nAction = HashName("InputMessage");
    tMessage.pData = nullptr;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    tMessage.bFlag = false;
    sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, pEvent, sizeof(MouseEvent_1405E3E10));
    if (g_0000000141E076A8)
        g_0000000141E076A8->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_1406217B0*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
    bool bTaken;
    if (g_0000000141E076A8)
        bTaken = g_0000000141E076A8->pending;
    else
        bTaken = false;
    y = pEvent->y;
    x = pEvent->x;
    g_0000000141E076A4 = bTaken;
    sub_00000001405E3A20(x, y, false);
    return g_0000000141E076A4;
}

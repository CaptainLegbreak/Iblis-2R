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
struct MouseEvent_1405E3D10
{
    int unknown;                    // 0x00
    int x;                          // 0x04
    int y;                          // 0x08
    char unk0C[0x2C];
};

extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141E076A5;   // 0x0000000141E076A5
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
inline int CLIENT_GetInputMode() { return g_0000000141DEBBA8; }
void sub_0000000140133C20(int, int);   // 0x0000000140133C20

void* sub_0000000140133DC0();   // 0x0000000140133DC0
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30

// The left mouse button went up: moves the cursor there and, if the press belonged to the UI, posts the event to
// InputMessage as LeftMouseButtonUp. Says whether the UI took it.
// 0x00000001405E3D10
bool sub_00000001405E3D10(const MouseEvent_1405E3D10* pEvent)
{
    int y = pEvent->y;
    int x = pEvent->x;
    g_0000000141DEBB2C = true;
    sub_0000000140133C20(x, y);
    if (CLIENT_GetInputMode() == 4)
        sub_0000000140133D30(sub_0000000140133DC0());
    if (!g_0000000141E076A5)
        return false;
    Message_1406217B0 tMessage;
    unsigned long long nTarget = HashName("LeftMouseButtonUp");
    unsigned long long nAction = HashName("InputMessage");
    tMessage.pData = nullptr;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    tMessage.bFlag = false;
    sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, pEvent, sizeof(MouseEvent_1405E3D10));
    if (g_0000000141E076A8)
        g_0000000141E076A8->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_1406217B0*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
    if (g_0000000141E076A8)
        return g_0000000141E076A8->pending;
    return false;
}

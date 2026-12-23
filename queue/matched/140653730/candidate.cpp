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
struct MouseEvent_140653730
{
    int unknown;                    // 0x00
    int x;                          // 0x04
    int y;                          // 0x08
    char unk0C[0x2C];
};

extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EF690C;   // 0x0000000141EF690C
int sub_000000014015FE80();   // 0x000000014015FE80
void sub_00000001400A1E60();   // 0x00000001400A1E60
void sub_00000001406532F0(int nX, int nY, bool bLeft);   // 0x00000001406532F0
void sub_000000014015F160(int, int);   // 0x000000014015F160

// The right mouse button went down: moves the cursor there, posts the event to InputMessage as RightMouseButtonDown,
// remembers whether the UI took it and passes the press on.
// 0x0000000140653730
bool sub_0000000140653730(const MouseEvent_140653730* pEvent)
{
    int y = pEvent->y;
    int x = pEvent->x;
    g_0000000141EDADCC = true;
    sub_000000014015F160(x, y);
    if (sub_000000014015FE80() == 5)
    {
        sub_00000001400A1E60();
        return true;
    }

    Message_140691340 tMessage;
    unsigned long long nTarget = HashName("RightMouseButtonDown");
    unsigned long long nAction = HashName("InputMessage");
    tMessage.pData = nullptr;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    tMessage.bFlag = false;
    sub_00000001406577E0((Buffer_1406577E0*)&tMessage, pEvent, sizeof(MouseEvent_140653730));
    if (g_0000000141EF6910)
        g_0000000141EF6910->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_140691340*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
    bool bTaken;
    if (g_0000000141EF6910)
        bTaken = g_0000000141EF6910->pending;
    else
        bTaken = false;
    y = pEvent->y;
    x = pEvent->x;
    g_0000000141EF690C = bTaken;
    sub_00000001406532F0(x, y, false);
    return g_0000000141EF690C;
}

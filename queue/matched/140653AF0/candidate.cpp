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
struct Message_140653AF0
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
    virtual void Post(Message_140653AF0* pMessage);

    char a08[0xB0];
    bool pending;                  // 0xB8
    char aB9[0xD0 - 0xB9];
    void* group;                   // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_140653AF0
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

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_000000014065CCD0(void* pObject, bool bValue);   // 0x000000014065CCD0

// Posts the scroll event to the input message and returns whether the UI handled it.
// 0x0000000140653AF0
bool sub_0000000140653AF0(const void* pEvent)
{
    if (!g_0000000141EBE4B7)
    {
        Message_140653AF0 tMessage;
        unsigned long long nTarget = HashName("MouseScroll");
        unsigned long long nAction = HashName("InputMessage");
        tMessage.pData = nullptr;
        tMessage.nAction = nAction;
        tMessage.nTarget = nTarget;
        tMessage.bFlag = false;
        sub_00000001406577E0((Buffer_1406577E0*)&tMessage, pEvent, 0x38);
        if (g_0000000141EF6910)
            g_0000000141EF6910->Post(&tMessage);
        if (tMessage.pData)
            reinterpret_cast<Allocator_140653AF0*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
        bool bHandled;
        if (g_0000000141EF6910)
        {
            bHandled = g_0000000141EF6910->pending;
            sub_000000014065CCD0(g_0000000141EF6910->group, true);
        }
        else
            bHandled = false;
        return bHandled;
    }
    return true;
}

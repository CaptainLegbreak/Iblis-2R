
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
struct Message_1404D1030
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
    virtual void Post(Message_1404D1030* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_1404D1030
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

struct Widget;
struct Object_140CC84C0;
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600

// Asks the panel manager to open the character select panel, then refreshes that panel when the UI has it.
// 0x00000001404D1030
void sub_00000001404D1030()
{
    {
    Message_1404D1030 tMessage;
    unsigned long long nTarget = HashName("OpenPanel");
    unsigned long long nAction = HashName("PanelManager");
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    sub_00000001406577E0((Buffer_1406577E0*)&tMessage, "CharacterSelectPanel", 0x15);
    tMessage.bFlag = true;
    if (g_0000000141EF6910)
        g_0000000141EF6910->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_1404D1030*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
    }
    if (g_0000000141EF6910)
    {
        Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, "CharacterSelectPanel");
        if (pPanel)
            sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pPanel));
    }
}

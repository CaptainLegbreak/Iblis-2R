#include <string.h>

unsigned long long sub_00000001400649B0(const char* pszText, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_1406577E0
{
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A message to a named UI manager, with an optional payload it owns.
struct Event_140D431F0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct Manager_140D431F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D431F0* pEvent);
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Panel_140D431F0
{
    char unk0x000[0x08];
    const char* pszName;                    // 0x008
    char unk0x010[0x558 - 0x10];
    int nState;                             // 0x558
};
void sub_0000000140D426A0(Panel_140D431F0* pPanel, int nState);   // 0x0000000140D426A0

// FNV-1a, with the first character's step worked out by the compiler.
inline unsigned long long HashName_140D431F0(const char* pszName)
{
    return sub_00000001400649B0(pszName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pszName) * 0x100000001B3ull);
}

// When the panel is in state 1, puts it back to 0 and tells the character-create screen it is no longer hovered, by name.
// 0x0000000140D431F0
void sub_0000000140D431F0(Panel_140D431F0* pPanel)
{
    if (pPanel->nState != 1)
        return;
    sub_0000000140D426A0(pPanel, 0);
    unsigned long long nEvent = HashName_140D431F0("Unhover");
    unsigned long long nManager = HashName_140D431F0("CharacterCreate");
    Event_140D431F0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    if (pPanel->pszName)
    {
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), pPanel->pszName, strlen(pPanel->pszName) + 1);
        tEvent.bFlag = true;
    }
    Manager_140D431F0* pReceiver = reinterpret_cast<Manager_140D431F0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(tEvent.pData);
}

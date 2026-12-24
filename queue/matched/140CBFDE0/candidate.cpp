#include <string.h>

unsigned long long sub_000000014005FAB0(const char* pszText, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_1405E7EA0
{
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A message to a named UI manager, with an optional payload it owns.
struct Event_140CBFDE0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct Manager_140CBFDE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CBFDE0* pEvent);
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Panel_140CBFDE0
{
    char unk0x000[0x08];
    const char* pszName;                    // 0x008
    char unk0x010[0x558 - 0x10];
    int nState;                             // 0x558
};
void sub_0000000140CBF290(Panel_140CBFDE0* pPanel, int nState);   // 0x0000000140CBF290

// FNV-1a, with the first character's step worked out by the compiler.
inline unsigned long long HashName_140CBFDE0(const char* pszName)
{
    return sub_000000014005FAB0(pszName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pszName) * 0x100000001B3ull);
}

// When the panel is in state 1, puts it back to 0 and tells the character-create screen it is no longer hovered, by name.
// 0x0000000140CBFDE0
void sub_0000000140CBFDE0(Panel_140CBFDE0* pPanel)
{
    if (pPanel->nState != 1)
        return;
    sub_0000000140CBF290(pPanel, 0);
    unsigned long long nEvent = HashName_140CBFDE0("Unhover");
    unsigned long long nManager = HashName_140CBFDE0("CharacterCreate");
    Event_140CBFDE0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    if (pPanel->pszName)
    {
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), pPanel->pszName, strlen(pPanel->pszName) + 1);
        tEvent.bFlag = true;
    }
    Manager_140CBFDE0* pReceiver = reinterpret_cast<Manager_140CBFDE0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(&tEvent);
    if (tEvent.pData)
        reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18)->Free(tEvent.pData);
}

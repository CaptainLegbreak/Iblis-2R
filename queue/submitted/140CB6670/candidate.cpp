// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_1400649B0
{
// FNV-1a over a NUL-terminated string, continuing from the given hash.

// 0x00000001400649B0
static __declspec(noinline) unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
}

namespace Known_1406678E0
{
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void invoke(void*) = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};

// 0x1406678E0
static __declspec(noinline) void sub_00000001406678E0(Widget* panel, void* event)
{
    if (panel->active) {
        Widget** it = panel->begin + panel->count;
        while (it != panel->begin) {
            Widget* child = it[-1];
            --it;
            if (child->active)
                child->invoke(event);
        }
    }
}
}

struct Widget;
void sub_00000001400789F0();   // 0x00000001400789F0

struct InputData_140CB6670
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
    char aUnk14[0x15 - 0x14];
    bool bKeyRepeat;                        // 0x15
    char aUnk16[0x1A - 0x16];
    bool bActionRepeat;                     // 0x1A
};
struct Message_140CB6670
{
    long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    InputData_140CB6670* pData;             // 0x10
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// Front-end panel handler: "go to main menu" navigation, or the first controller action / Escape key while no input
// is pending, returns to the main menu (the input is then marked handled). Every message also goes to the base handler.
// 0x0000000140CB6670
void sub_0000000140CB6670(Widget* pThis, Message_140CB6670* pMessage)
{
    unsigned long long nFrontEnd = Known_1400649B0::sub_00000001400649B0((const char*)"rontEndNavigation", (unsigned long long)0xaf63fb4c86022139ull);
    unsigned long long nTarget = *(volatile long long*)&pMessage->nTarget;
    if (nTarget == nFrontEnd)
    {
        if (pMessage->nAction == Known_1400649B0::sub_00000001400649B0((const char*)"oMainMenu", (unsigned long long)0xaf64094c86023903ull))
            sub_00000001400789F0();
    }
    else if (nTarget == Known_1400649B0::sub_00000001400649B0((const char*)"nputMessage", (unsigned long long)0xaf64044c86023084ull)
        && (!g_0000000141EF6910 || !g_0000000141EF6910->pending))
    {
        InputData_140CB6670* pData = pMessage->pData;
        bool bBack = false;
        if (pMessage->nAction == Known_1400649B0::sub_00000001400649B0((const char*)"ontrollerActionBegin", (unsigned long long)0xaf63fe4c86022652ull))
            bBack = !pData->bActionRepeat && pData->nCode == 0;
        else if (pMessage->nAction == Known_1400649B0::sub_00000001400649B0((const char*)"eyDown", (unsigned long long)0xaf64064c860233eaull))
            bBack = !pData->bKeyRepeat && pData->nCode == 27;
        if (bBack)
        {
            sub_00000001400789F0();
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
        }
    }
    Known_1406678E0::sub_00000001406678E0((Known_1406678E0::Widget*)pThis, (void*)pMessage);
}

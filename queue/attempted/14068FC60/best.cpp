// Ported from D2R 93847 0x000000014089F760 by tools/port93847.py (pair: caller vote, medium). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x0000000140078490, 0x0000000140857F30, 0x00000001412277A0, 0x00000001412A5A20, 0x00000001412A5D30
// INLINE? 0x00000001412277A0 has no pair here, and 93847 verified it: refs/d2r93847/inline/1412277A0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x00000001412A5A20 has no pair here, and 93847 verified it: refs/d2r93847/inline/1412A5A20.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x00000001412A5D30 has no pair here, and 93847 verified it: refs/d2r93847/inline/1412A5D30.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// 0x000000014068FC60  Source/D2UI/PanelManager.cpp
// D2R-only (widget UI): PanelManager::GetChildPanel (named by its profiler site, line 1306): inside a profiler
// scope, looks the name up among the open panels (+0x88, returned), then the closing ones (+0xA0, null), then
// among the manager's own child widgets, returned only when the widget sits under the current root (0x140857F30).
// Profiler scope as in queue/matched/14018DB60; node walk as in queue/matched/1401E5B90.
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)

struct ProfilerSite
{
    const char* szSignature;                         // +0x00
    const char* szFunction;                          // +0x08
    const char* szFile;                              // +0x10
    int nLine;                                       // +0x18
};

#pragma pack(push, 1)
struct ProfilerEvent
{
    unsigned char nType;                             // +0x00
    unsigned long long nTicks;                       // +0x01
    const ProfilerSite* pSite;                       // +0x09
    char _unk0x11[0xF];
};
#pragma pack(pop)

struct ProfilerBuffer
{
    char _unk0x00[0x28];
    unsigned long long nCount;                       // +0x28
    char _unk0x30[0x18];
    ProfilerEvent* pEvents;                          // +0x48
};

extern "C" char __iso_volatile_load8(const volatile char*);
extern "C" __int64 __iso_volatile_load64(const volatile __int64*);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(__iso_volatile_load8)
#pragma intrinsic(__iso_volatile_load64)
#pragma intrinsic(_ReadWriteBarrier)

struct AtomicBool
{
    bool bValue;

    bool load() const
    {
        char nByte = __iso_volatile_load8(reinterpret_cast<const volatile char*>(&bValue));
        _ReadWriteBarrier();
        return reinterpret_cast<bool&>(nByte);
    }
};

struct AtomicU64
{
    unsigned long long nValue;

    unsigned long long load() const
    {
        unsigned long long nResult = __iso_volatile_load64(reinterpret_cast<const volatile __int64*>(&nValue));
        _ReadWriteBarrier();
        return nResult;
    }
};

struct ProfilerContext
{
    char _unk0x000[0x118];
    AtomicBool bEnabled;                             // +0x118
    char _unk0x119[0x7];
    AtomicU64 nFrame;                                // +0x120
};

void sub_0000000140078490(ProfilerBuffer* pBuffer, unsigned long long nCount);   // 0xUNPAIRED_0000000140078490
ProfilerContext* sub_00000001412A5A20();   // 0xUNPAIRED_00000001412A5A20
ProfilerBuffer* sub_00000001412A5D30();   // 0xUNPAIRED_00000001412A5D30

struct ProfilerScope
{
    bool bActive;
    unsigned long long nFrame;

    ProfilerScope(const ProfilerSite* pSite)
    {
        if (sub_00000001412A5A20()->bEnabled.load())
        {
            bActive = true;
            nFrame = sub_00000001412A5A20()->nFrame.load();
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xD;
            pEvent->nTicks = __rdtsc();
            pEvent->pSite = pSite;
            pBuffer->nCount = nCount + 1;
        }
        else
        {
            bActive = false;
        }
    }

    ~ProfilerScope()
    {
        if (bActive && sub_00000001412A5A20()->nFrame.load() == nFrame)
        {
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xF;
            pEvent->nTicks = __rdtsc();
            pBuffer->nCount = nCount + 1;
        }
    }
};

struct D2WidgetNameStrc;
struct D2WidgetNodeStrc
{
    unsigned char pad0000[0x10];
    D2WidgetNodeStrc* pParent;                       // +0x10
};

struct D2WidgetStrc
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual D2WidgetNodeStrc* GetNode();

    D2WidgetNameStrc* pName;                         // +0x08
};

struct D2PanelVectorStrc
{
    D2WidgetStrc** pData;                            // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned long long nCapacity;                    // +0x10

    D2WidgetStrc** begin() const { return pData; }
    D2WidgetStrc** end() const { return pData + nSize; }
};

struct D2PanelManagerStrc : D2WidgetStrc
{
    char _unk0x10[0x78];
    D2PanelVectorStrc tPanels;                       // +0x88
    D2PanelVectorStrc tClosingPanels;                // +0xA0
};

int sub_00000001412277A0(D2WidgetNameStrc* pName, const char* szName);   // 0xUNPAIRED_00000001412277A0
D2WidgetStrc* sub_0000000140667550(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140667550
D2WidgetNodeStrc* sub_0000000140857F30();   // 0xUNPAIRED_0000000140857F30

// 0x000000014068FC60
D2WidgetStrc* sub_000000014068FC60_GetChildPanel(D2PanelManagerStrc* pManager, const char* szName)
{
    static const ProfilerSite tSite = { "class Panel *__cdecl PanelManager::GetChildPanel(const char *) const", "PanelManager::GetChildPanel", "D2UI\\src\\PanelManager.cpp", 1306 };
    ProfilerScope tScope(&tSite);

    for (D2WidgetStrc* pPanel : pManager->tPanels)
    {
        if (!sub_00000001412277A0(pPanel->pName, szName))
        {
            return pPanel;
        }
    }

    for (D2WidgetStrc* pPanel : pManager->tClosingPanels)
    {
        if (!sub_00000001412277A0(pPanel->pName, szName))
        {
            return nullptr;
        }
    }

    D2WidgetStrc* pWidget = sub_0000000140667550(pManager, szName);
    if (pWidget)
    {
        D2WidgetNodeStrc* pRoot = sub_0000000140857F30();
        for (D2WidgetNodeStrc* pNode = pWidget->GetNode(); pNode; pNode = pNode->pParent)
        {
            if (pNode == pRoot)
            {
                return pWidget;
            }
        }
    }

    return nullptr;
}

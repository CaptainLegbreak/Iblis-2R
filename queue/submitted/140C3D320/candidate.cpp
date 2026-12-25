// A widget's type: its parent type at 0x10.
struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;
};

struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
};

struct UI;
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
Widget* sub_0000000140C3BC70(Widget* pRoot, int nQuest);   // 0x0000000140C3BC70
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

#pragma pack(push, 1)
struct QuestSlot_140C3D320
{
    unsigned short nSpeech;                 // 0x00
    char aPad02;
    unsigned char nQuest;                   // 0x03
    char aPad04[6];
    int nActive;                            // 0x0A
    char aPad0E[0x13C - 0x0E];
};
#pragma pack(pop)

inline bool FindSpeech_140C3D320(Widget* pThis, int* pSpeech)
{
    QuestSlot_140C3D320* pSlots = (QuestSlot_140C3D320*)((char*)pThis + 0x39E);
    for (long long i = 0; i < 6; ++i)
    {
        QuestSlot_140C3D320* pSlot = &pSlots[i];
        if (pSlot->nActive)
        {
            Widget* pQuest = sub_0000000140C3BC70(pThis, pSlot->nQuest);
            if (pQuest && *((bool*)pQuest + 0xAB0))
            {
                unsigned int nSpeech = pSlot->nSpeech;
                if (nSpeech - 0xE8C > 1)
                {
                    if (pSpeech)
                        *pSpeech = nSpeech;
                    return true;
                }
            }
        }
    }
    return false;
}

// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x0000000140C3D320
bool sub_0000000140C3D320(Widget* pThis, int* pSpeech)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    if (g_0000000141E076A8)
    {
        Widget* pPanel = sub_0000000140620140(g_0000000141E076A8, "QuestLogSpeechPanel");
        if (pPanel && *((bool*)pPanel + 0x51))
            return false;
    }
    return FindSpeech_140C3D320(pThis, pSpeech);
}

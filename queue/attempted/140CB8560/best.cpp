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
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
Widget* sub_0000000140CB6DF0(Widget* pRoot, int nQuest);   // 0x0000000140CB6DF0
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

#pragma pack(push, 1)
struct QuestSlot_140CB8560
{
    unsigned short nSpeech;                 // 0x00
    char aPad02;
    unsigned char nQuest;                   // 0x03
    char aPad04[6];
    int nActive;                            // 0x0A
    char aPad0E[0x13C - 0x0E];
};
#pragma pack(pop)

inline bool FindSpeech_140CB8560(Widget* pThis, int* pSpeech)
{
    QuestSlot_140CB8560* pSlots = (QuestSlot_140CB8560*)((char*)pThis + 0x39E);
    for (long long i = 0; i < 6; ++i)
    {
        QuestSlot_140CB8560* pSlot = &pSlots[i];
        if (pSlot->nActive)
        {
            Widget* pQuest = sub_0000000140CB6DF0(pThis, pSlot->nQuest);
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

// 0x0000000140CB8560
bool sub_0000000140CB8560(Widget* pThis, int* pSpeech)
{
    if (g_0000000141EF6910)
    {
        Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, "QuestLogSpeechPanel");
        if (pPanel && *((bool*)pPanel + 0x51))
            return false;
    }
    return FindSpeech_140CB8560(pThis, pSpeech);
}

// Sets the audio format on a registered object: 0x24 when the object is missing or not in the registry's list,
// 0x20 when it is locked, 0x25 when the sample rate is outside 8000..192000, 0x4D when there are more than 16
// channels; otherwise stores the values and reapplies the format.
struct Node_0000000140D7F1E0
{
    Node_0000000140D7F1E0* pNext;      // 0x00
};

struct List_0000000140D7F1E0
{
    void* pUnk00;
    Node_0000000140D7F1E0 tHead;       // 0x08
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

struct Object_140D7F150
{
    char pad0000[8];
    Node_0000000140D7F1E0 tLink;       // 0x08
    char pad0010[0x21 - 0x10];
    bool bLocked;                      // 0x21
    char pad0022[0x7C4 - 0x22];
    int nBits;                         // 0x7C4
    int nSampleRate;                   // 0x7C8
    char pad07CC[0x7D0 - 0x7CC];
    int nChannels;                     // 0x7D0
    char pad07D4[0x96A0 - 0x7D4];
    int nLayout;                       // 0x96A0
    char pad96A4[0x9770 - 0x96A4];
    int nMode;                         // 0x9770
};

int sub_0000000140D8B130(Object_140D7F150* pObject, int nMode);   // 0x0000000140D8B130

inline bool IsRegistered_140D7F150(Node_0000000140D7F1E0* pTarget)
{
    List_0000000140D7F1E0* pList = (List_0000000140D7F1E0*)g_0000000141998658->pFirst;
    Node_0000000140D7F1E0* pNode = pList->tHead.pNext;
    do
    {
        if (pNode == pTarget)
            return true;
        pNode = pNode->pNext;
    } while (pNode != &pList->tHead);
    return false;
}

// 0x0000000140D7F150
int sub_0000000140D7F150(Object_140D7F150* pObject, int nSampleRate, int nBits, int nUnused, int nChannels, int nLayout)
{
    if (!pObject || !IsRegistered_140D7F150(&pObject->tLink))
        return 0x24;
    if (pObject->bLocked)
        return 0x20;
    if ((unsigned int)(nSampleRate - 8000) <= 184000)
    {
        if (nChannels <= 16)
        {
            pObject->nLayout = nLayout;
            pObject->nSampleRate = nSampleRate;
            pObject->nBits = nBits;
            if (nChannels > 0)
                pObject->nChannels = nChannels;
            return sub_0000000140D8B130(pObject, pObject->nMode);
        }
        return 0x4D;
    }
    return 0x25;
}

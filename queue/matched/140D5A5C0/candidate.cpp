struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link_140D5A5C0 { Link_140D5A5C0* pNext; Link_140D5A5C0* pPrev; };
struct Registry_140D5A5C0 { void* pUnk00; Link_140D5A5C0 tHead; };
struct Item_140D5A4B0
{
    char unk0x00[0x80];
    float fValue;                       // 0x80
};
struct Entry_140D5A5C0 { void* pUnk00; Link_140D5A5C0 tLink; char aUnk18[0x95B8-0x18]; Item_140D5A4B0* pInfo; };
struct Source_140D5A5C0
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual bool IsReady();
    char aUnk08[0x10];
    Entry_140D5A5C0* pEntry;
};

int sub_0000000140D95660(Item_140D5A4B0* pInfo);   // 0x0000000140D95660

// Sets the registered entry's value (clamped to 0..1) and applies it; false when the source is not ready,
// the entry is not registered, or applying fails.
// 0x0000000140D5A5C0
bool sub_0000000140D5A5C0(Source_140D5A5C0* pSource, float fValue)
{
    if (!pSource->IsReady())
        return false;
    Entry_140D5A5C0* pEntry = pSource->pEntry;
    if (!pEntry)
        return false;
    Registry_140D5A5C0* pRegistry = (Registry_140D5A5C0*)g_0000000141998658->pFirst;
    Link_140D5A5C0* pLink = pRegistry->tHead.pNext;
    do
    {
        if (pLink == &pEntry->tLink)
        {
            Item_140D5A4B0* pInfo = pEntry->pInfo;
            if (!pInfo)
                return false;
            float fClamped = 0.0f > fValue ? 0.0f : fValue;
            pInfo->fValue = 1.0f < fClamped ? 1.0f : fClamped;
            if (sub_0000000140D95660(pInfo) != 0)
                return false;
            return true;
        }
        pLink = pLink->pNext;
    } while (pLink != &pRegistry->tHead);
    return false;
}

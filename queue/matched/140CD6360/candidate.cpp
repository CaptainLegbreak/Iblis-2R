struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
struct Link_140CD6360 { Link_140CD6360* pNext; Link_140CD6360* pPrev; };
struct Registry_140CD6360 { void* pUnk00; Link_140CD6360 tHead; };
struct Item_140CD6250
{
    char unk0x00[0x80];
    float fValue;                       // 0x80
};
struct Entry_140CD6360 { void* pUnk00; Link_140CD6360 tLink; char aUnk18[0x95B8-0x18]; Item_140CD6250* pInfo; };
struct Source_140CD6360
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual bool IsReady();
    char aUnk08[0x10];
    Entry_140CD6360* pEntry;
};

int sub_0000000140D11390(Item_140CD6250* pInfo);   // 0x0000000140D11390

// Sets the registered entry's value (clamped to 0..1) and applies it; false when the source is not ready,
// the entry is not registered, or applying fails.
// 0x0000000140CD6360
bool sub_0000000140CD6360(Source_140CD6360* pSource, float fValue)
{
    if (!pSource->IsReady())
        return false;
    Entry_140CD6360* pEntry = pSource->pEntry;
    if (!pEntry)
        return false;
    Registry_140CD6360* pRegistry = (Registry_140CD6360*)g_00000001418A95B8->pFirst;
    Link_140CD6360* pLink = pRegistry->tHead.pNext;
    do
    {
        if (pLink == &pEntry->tLink)
        {
            Item_140CD6250* pInfo = pEntry->pInfo;
            if (!pInfo)
                return false;
            float fClamped = 0.0f > fValue ? 0.0f : fValue;
            pInfo->fValue = 1.0f < fClamped ? 1.0f : fClamped;
            if (sub_0000000140D11390(pInfo) != 0)
                return false;
            return true;
        }
        pLink = pLink->pNext;
    } while (pLink != &pRegistry->tHead);
    return false;
}

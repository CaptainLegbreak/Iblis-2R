struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link_140D5A540 { Link_140D5A540* pNext; Link_140D5A540* pPrev; };
struct Registry_140D5A540 { void* pUnk00; Link_140D5A540 tHead; };
struct Info_140D5A540 { char aUnk00[0x80]; int nValue; };
struct Entry_140D5A540 { void* pUnk00; Link_140D5A540 tLink; char aUnk18[0x95B8-0x18]; Info_140D5A540* pInfo; };
struct Source_140D5A540
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual bool IsReady();
    char aUnk08[0x10];
    Entry_140D5A540* pEntry;
};
// 0x0000000140D5A540
bool sub_0000000140D5A540(Source_140D5A540* pSource, int* pOut)
{
    if (!pSource->IsReady())
        return false;
    Entry_140D5A540* pEntry = pSource->pEntry;
    if (!pEntry)
        return false;
    Registry_140D5A540* pRegistry = (Registry_140D5A540*)g_0000000141998658->pFirst;
    Link_140D5A540* pLink = pRegistry->tHead.pNext;
    do
    {
        if (pLink == &pEntry->tLink)
        {
            Info_140D5A540* pInfo = pEntry->pInfo;
            if (!pInfo || !pOut)
                return false;
            *pOut = pInfo->nValue;
            return true;
        }
        pLink = pLink->pNext;
    } while (pLink != &pRegistry->tHead);
    return false;
}

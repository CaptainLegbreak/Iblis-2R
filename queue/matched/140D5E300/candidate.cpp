struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link_140D5E300 { Link_140D5E300* pNext; Link_140D5E300* pPrev; };
struct Registry_140D5E300 { void* pUnk00; Link_140D5E300 tHead; };

typedef void (*Callback_140D5E300)(void* pContext);
void sub_0000000140D58250(void* pContext);   // 0x0000000140D58250

struct Entry_140D5E300 { void* pUnk00; Link_140D5E300 tLink; char aUnk18[0x93C0-0x18]; Callback_140D5E300 pfnCallback; };
struct Source_140D5E300
{
    char aUnk00[0x18];
    Entry_140D5E300* pEntry;            // 0x18
    char aUnk20[0xF0-0x20];
    void* pListener;                    // 0xF0
};

inline bool IsRegistered_140D5E300(Entry_140D5E300* pEntry)
{
    Registry_140D5E300* pRegistry = (Registry_140D5E300*)g_0000000141998658->pFirst;
    Link_140D5E300* pLink = pRegistry->tHead.pNext;
    do
    {
        if (pLink == &pEntry->tLink)
            return true;
        pLink = pLink->pNext;
    } while (pLink != &pRegistry->tHead);
    return false;
}

// Sets or clears the listener; while the entry is still registered, installs or removes its callback.
// 0x0000000140D5E300
bool sub_0000000140D5E300(Source_140D5E300* pSource, void* pListener)
{
    Entry_140D5E300* pEntry = pSource->pEntry;
    if (!pListener)
    {
        pSource->pListener = nullptr;
        if (!pEntry)
            return false;
        if (IsRegistered_140D5E300(pEntry))
        {
            pEntry->pfnCallback = nullptr;
            return true;
        }
        return false;
    }
    pSource->pListener = pListener;
    if (!pEntry || !IsRegistered_140D5E300(pEntry))
    {
        pSource->pListener = nullptr;
        return false;
    }
    pEntry->pfnCallback = sub_0000000140D58250;
    return true;
}

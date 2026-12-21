struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link_140D59FD0 { Link_140D59FD0* pNext; Link_140D59FD0* pPrev; };
struct Registry_140D59FD0 { void* pUnk00; Link_140D59FD0 tHead; };
struct Entry_140D59FD0 { void* pUnk00; Link_140D59FD0 tLink; };

struct Queue_140D59FD0
{
    char aUnk00[0x18];
    void* pPending;                                     // +0x18
};

struct Source_140D59FD0
{
    char aUnk00[0x18];
    Entry_140D59FD0* pEntry;                            // 0x18
    char aUnk20[0x30];
    Queue_140D59FD0 tQueue;                             // 0x50
};

void sub_0000000140CA7FF0(Queue_140D59FD0* pQueue);   // 0x0000000140CA7FF0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140D8D4F0(Entry_140D59FD0* pEntry);   // 0x0000000140D8D4F0

// Drains the source's queue, then, when its entry is still linked in the global registry, hands the entry on.
// 0x0000000140D59FD0
void sub_0000000140D59FD0(Source_140D59FD0* pSource)
{
    while (pSource->tQueue.pPending)
        sub_0000000140CA7FF0(&pSource->tQueue);
    Entry_140D59FD0* pEntry = pSource->pEntry;
    if (!pEntry)
        return;
    Registry_140D59FD0* pRegistry = (Registry_140D59FD0*)g_0000000141998658->pFirst;
    Link_140D59FD0* pLink = pRegistry->tHead.pNext;
    do
    {
        if (pLink == &pEntry->tLink)
        {
            sub_0000000140D8D4F0(pEntry);
            return;
        }
        pLink = pLink->pNext;
    } while (pLink != &pRegistry->tHead);
}

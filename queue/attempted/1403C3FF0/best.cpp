struct Info_1403C3FF0
{
    char _pad00[0x18];
    volatile unsigned int nFlags;   // 0x18
};

struct Event_1403C3FF0
{
    int nType;                      // 0x00
    char _pad04[0x10 - 0x04];
    Info_1403C3FF0* pInfo;          // 0x10
};

void sub_000000014031C6E0(void* pArg1, void* pArg2, Event_1403C3FF0* pEvent, bool bFlag);   // 0x000000014031C6E0

// 0x00000001403C3FF0
bool sub_00000001403C3FF0(void* pArg1, void* pArg2, Event_1403C3FF0* pEvent)
{
    if (pEvent && pEvent->nType == 4 && pEvent->pInfo && (pEvent->pInfo->nFlags & 0x10))
    {
        return false;
    }

    sub_000000014031C6E0(pArg1, pArg2, pEvent, true);
    return true;
}

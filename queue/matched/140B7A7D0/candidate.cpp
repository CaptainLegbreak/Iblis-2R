// iblis: lang:c
// libcurl Curl_expire_clear: with a multi handle and an expire time set, takes the handle's node out of the
// multi's timeout splay tree, empties its timeout list and clears the time.
typedef struct Node_140B93870 Node_140B93870;
int sub_0000000140B93A60(Node_140B93870* t, Node_140B93870* pRemove, Node_140B93870** ppNewRoot);   // 0x0000000140B93A60

typedef struct Link_140B937E0 Link_140B937E0;
struct Link_140B937E0
{
    void* pOwner;                               // 0x00
    Link_140B937E0* pPrev;                      // 0x08
    Link_140B937E0* pNext;                      // 0x10
};

typedef struct List_140B937E0 List_140B937E0;
struct List_140B937E0
{
    Link_140B937E0* pHead;                      // 0x00
    Link_140B937E0* pTail;                      // 0x08
    void (*pfnRemoved)(void* pContext, void* pOwner);   // 0x10
    unsigned long long nCount;                  // 0x18
};
void sub_0000000140B937E0(List_140B937E0* pList, Link_140B937E0* pLink, void* pContext);   // 0x0000000140B937E0

typedef struct Easy_140B7A7D0 Easy_140B7A7D0;
void sub_0000000140B80970(Easy_140B7A7D0* data, const char* fmt, ...);   // 0x0000000140B80970
extern const char g_000000014177F608[];   // 0x000000014177F608

typedef struct Multi_140B7A7D0
{
    char pad00[0xB0];
    Node_140B93870* timetree;               // 0xB0
} Multi_140B7A7D0;

typedef struct Curltime_140B7A7D0
{
    long long tv_sec;
    int tv_usec;
} Curltime_140B7A7D0;

struct Easy_140B7A7D0
{
    char pad000[0xD8];
    Multi_140B7A7D0* multi;                 // 0xD8
    char pad0E0[0xE68 - 0xE0];
    Curltime_140B7A7D0 expiretime;          // 0xE68
    char timenode[0x38];                    // 0xE78
    List_140B937E0 timeoutlist;             // 0xEB0
};

// 0x0000000140B7A7D0
void sub_0000000140B7A7D0(Easy_140B7A7D0* data)
{
    Multi_140B7A7D0* multi = data->multi;
    Curltime_140B7A7D0* nowp = &data->expiretime;
    if (!multi)
        return;
    if (nowp->tv_sec || nowp->tv_usec)
    {
        List_140B937E0* list = &data->timeoutlist;
        int rc = sub_0000000140B93A60(multi->timetree, (Node_140B93870*)data->timenode, &multi->timetree);
        if (rc)
            sub_0000000140B80970(data, g_000000014177F608, rc);
        while (list->nCount > 0)
            sub_0000000140B937E0(list, list->pTail, 0);
        nowp->tv_sec = 0;
        nowp->tv_usec = 0;
    }
}

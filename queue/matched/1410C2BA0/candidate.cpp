int sub_0000000140B04400(void* pObject, int nValue, ...);   // 0x0000000140B04400
int sub_0000000140AFCB20(void* pMulti, void* pEasy);   // 0x0000000140AFCB20
int sub_0000000140AFF500(void* pMulti, int* pRunning);   // 0x0000000140AFF500

struct HeaderList_1410C2BA0
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
};

struct Request_1410C2BA0
{
    void* pParent;                          // 0x00
    Request_1410C2BA0* pLeft;               // 0x08
    Request_1410C2BA0* pRight;              // 0x10
    char nColor;                            // 0x18
    char aPad19[7];                         // 0x19
    unsigned int nId;                       // 0x20
    char aUnknown24[0xA0 - 0x24];
    void* pEasy;                            // 0xA0
    HeaderList_1410C2BA0* pHeaders;         // 0xA8
};

struct RequestTree_1410C2BA0
{
    Request_1410C2BA0* pRoot;               // 0x00 (anchor)
    Request_1410C2BA0* pBegin;              // 0x08
    Request_1410C2BA0* pLast;               // 0x10
    char nColor;                            // 0x18
    unsigned long long nSize;               // 0x20

    Request_1410C2BA0* End() { return reinterpret_cast<Request_1410C2BA0*>(this); }

    Request_1410C2BA0* Find(unsigned int nId)
    {
        Request_1410C2BA0* pFound = End();
        Request_1410C2BA0* pNode = pRoot;
        while (pNode)
        {
            if (!(pNode->nId < nId))
            {
                pFound = pNode;
                pNode = pNode->pLeft;
            }
            else
                pNode = pNode->pRight;
        }
        if (pFound == End() || nId < pFound->nId)
            return End();
        return pFound;
    }
};

struct Client_1410C2BA0
{
    void* pVtbl;                            // 0x00
    RequestTree_1410C2BA0 tRequests;        // 0x08
    char aUnknown30[0x88 - 0x30];
    void* pMulti;                           // 0x88
    bool bBusy;                             // 0x90

    bool Cancel(unsigned int nId);
};

// Finds the request with this id; if there is one, clears its header option, removes its handle from the multi
// handle, runs the multi handle once and marks the client idle.
// 0x00000001410C2BA0
bool Client_1410C2BA0::Cancel(unsigned int nId)
{
    Request_1410C2BA0* pFound = tRequests.Find(nId);
    if (pFound != tRequests.End())
    {
        HeaderList_1410C2BA0* pHeaders = pFound->pHeaders;
        if (pHeaders->pLast != nullptr)
            sub_0000000140B04400(pFound->pEasy, 0x2714, pHeaders->pFirst);
        sub_0000000140AFCB20(pMulti, pFound->pEasy);
        int nRunning;
        sub_0000000140AFF500(pMulti, &nRunning);
        bBusy = false;
    }
    return true;
}

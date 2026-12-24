// Text for a result code: "succeeded." for 0, otherwise the message the code table holds (codes 3000 to 3034 share
// the 3000 entry), or the unhandled-error text when the table has none.
struct ResultNode_140C05CF0
{
    ResultNode_140C05CF0* pParent;
    ResultNode_140C05CF0* pLeft;                // 0x08
    ResultNode_140C05CF0* pRight;               // 0x10
    void* pUnk18;
    unsigned int nCode;                         // 0x20
    const char* pText;                          // 0x28
};
extern ResultNode_140C05CF0 g_0000000141C2FDA8;   // 0x0000000141C2FDA8

// 0x0000000140C05CF0
const char* sub_0000000140C05CF0(unsigned int nCode)
{
    if (nCode == 0)
        return "succeeded.";
    unsigned int nKey = (nCode - 3000 > 34) ? nCode : 3000;
    ResultNode_140C05CF0* pHead = &g_0000000141C2FDA8;
    ResultNode_140C05CF0* pNode = pHead->pParent;
    ResultNode_140C05CF0* pFound = pHead;
    while (pNode)
    {
        if (pNode->nCode >= nKey)
        {
            pFound = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pFound != pHead && nKey >= pFound->nCode)
        return pFound->pText;
    return "because of an unhandled error.";
}

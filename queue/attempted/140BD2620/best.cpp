// Appends a new 0x18-byte node (id, two zeroed words) at the end of a list, allocated from the process heap, then
// fills its second word through a call with (6, table, &out). The three import slots are not named in the tree.
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* hHeap, unsigned long dwFlags, unsigned long long dwBytes);

struct Node_0000000140BD2620
{
    unsigned short nId;
    void* pValue;                           // 0x08
    Node_0000000140BD2620* pNext;           // 0x10
};

struct List_0000000140BD2620
{
    void* p00;
    Node_0000000140BD2620* pHead;           // 0x08
};

List_0000000140BD2620* sub_0000000140BD1C80();   // 0x0000000140BD1C80

// 0x0000000140BD2620
void sub_0000000140BD2620(unsigned short nId)
{
    Node_0000000140BD2620** ppLink = &sub_0000000140BD1C80()->pHead;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = (Node_0000000140BD2620*)HeapAlloc(GetProcessHeap(), 4, 0x18);
    (*ppLink)->nId = nId;
}

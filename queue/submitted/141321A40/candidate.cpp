#include <atomic>
struct Source_141321F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205DA;   // 0x0000000141D205DA
#pragma pack(push, 1)
struct Message_141321A40
{
    unsigned char nKind;                    // 0x00
    int nValue;                             // 0x01
};
#pragma pack(pop)
void* sub_0000000141321590(unsigned char nType, bool bWait, unsigned int nSize, Message_141321A40** ppData, int* pIndex);   // 0x0000000141321590
void sub_00000001413216E0(void* pItem, int nIndex);   // 0x00000001413216E0

// Sends the five-byte answer through the source.
// 0x0000000141321A40
void sub_0000000141321A40(unsigned char nKind, int nValue)
{
    if (!g_0000000141D205DA)
        return;
    int nIndex = 0;
    Message_141321A40* pData = nullptr;
    void* pItem = sub_0000000141321590(2, true, sizeof(Message_141321A40), &pData, &nIndex);
    if (pItem)
    {
        Message_141321A40* p = pData; const int n = nIndex; p->nValue = nValue; p->nKind = nKind;
        sub_00000001413216E0(pItem, n);
        g_0000000141D21388->Release(pItem);
    }
}

#include <atomic>
struct Source_141321F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool Sign(const unsigned char* pModulus, void* pResult, const unsigned char* pExponent, unsigned int nSize, const unsigned char* pData, unsigned int nDataSize);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205DA;   // 0x0000000141D205DA
extern const unsigned char g_00000001416001F0[];   // 0x00000001416001F0
extern const unsigned char g_00000001416002F4[];   // 0x00000001416002F4
struct Result_141321F90;

// Checks the 256 bytes, taken in reverse order, against the fixed key. False when the source is closed.
// 0x0000000141322910
bool sub_0000000141322910(void* pTarget, Result_141321F90* pResult)
{
    if (!g_0000000141D205DA)
        return false;
    unsigned char aReversed[256];
    for (unsigned int i = 0; i < 256; ++i)
        aReversed[i] = static_cast<const unsigned char*>(pTarget)[255 - i];
    return g_0000000141D21388->Sign(aReversed, pResult, g_00000001416001F0, 256, g_00000001416002F4, 4);
}

// Under the object's lock, forwards a request to the inner handler at +0x68 when the object has a target and is
// neither closing nor closed; returns the handler's result, or false.
struct ILock_1412ED5E0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct Guard_1412ED5E0
{
    ILock_1412ED5E0* pLock;
    explicit Guard_1412ED5E0(ILock_1412ED5E0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412ED5E0() { pLock->Unlock(); }
};
struct Span_1412ED5E0
{
    const void* pData;
    unsigned long long nSize;
};
struct Handler_1412ED5E0;
bool sub_0000000141312BE0(Handler_1412ED5E0* pHandler, int nId, unsigned short nType, int nFlags, unsigned short nChannel, const Span_1412ED5E0* pData);   // 0x0000000141312BE0
struct Object_1412ED5E0
{
    char aUnk00[0x20];
    ILock_1412ED5E0* pLock;                 // 0x20
    char aUnk28[0x40];
    char tHandler[0x1D8];                   // 0x68
    bool bClosed;                           // 0x240
    bool bClosing;                          // 0x241
    char aUnk242[0x6];
    void* pTarget;                          // 0x248
};
// 0x00000001412ED5E0
bool sub_00000001412ED5E0(Object_1412ED5E0* pThis, int nId, unsigned short nType, int nFlags, unsigned short nChannel, const void* pData, unsigned long long nSize)
{
    Guard_1412ED5E0 tGuard(pThis->pLock);
    if (!pThis->pTarget || pThis->bClosing || pThis->bClosed)
        return false;
    Span_1412ED5E0 tData = { pData, nSize };
    return sub_0000000141312BE0(reinterpret_cast<Handler_1412ED5E0*>(pThis->tHandler), nId, nType, nFlags, nChannel, &tData);
}

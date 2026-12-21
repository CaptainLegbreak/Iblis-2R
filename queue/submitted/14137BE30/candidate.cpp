// Under the object's lock, forwards a request to the inner handler at +0x68 when the object has a target and is
// neither closing nor closed; returns the handler's result, or false.
struct ILock_14137BE30
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct Guard_14137BE30
{
    ILock_14137BE30* pLock;
    explicit Guard_14137BE30(ILock_14137BE30* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14137BE30() { pLock->Unlock(); }
};
struct Span_14137BE30
{
    const void* pData;
    unsigned long long nSize;
};
struct Handler_14137BE30;
bool sub_00000001413A1A50(Handler_14137BE30* pHandler, int nId, unsigned short nType, int nFlags, unsigned short nChannel, const Span_14137BE30* pData);   // 0x00000001413A1A50
struct Object_14137BE30
{
    char aUnk00[0x20];
    ILock_14137BE30* pLock;                 // 0x20
    char aUnk28[0x40];
    char tHandler[0x1D8];                   // 0x68
    bool bClosed;                           // 0x240
    bool bClosing;                          // 0x241
    char aUnk242[0x6];
    void* pTarget;                          // 0x248
};
// 0x000000014137BE30
bool sub_000000014137BE30(Object_14137BE30* pThis, int nId, unsigned short nType, int nFlags, unsigned short nChannel, const void* pData, unsigned long long nSize)
{
    Guard_14137BE30 tGuard(pThis->pLock);
    if (!pThis->pTarget || pThis->bClosing || pThis->bClosed)
        return false;
    Span_14137BE30 tData = { pData, nSize };
    return sub_00000001413A1A50(reinterpret_cast<Handler_14137BE30*>(pThis->tHandler), nId, nType, nFlags, nChannel, &tData);
}

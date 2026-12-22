// iblis: std:c++17
// Packs its arguments for the general form, with an empty callback, and passes them on.
struct Layout_1403767C0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bMovable;                          // 0x10
};
struct Handler_1403767C0
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void GetLayout(Layout_1403767C0* pLayout);
    virtual void Slot3();
    virtual void MoveTo(void* pTo);
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern void* g_0000000141732648[];   // 0x0000000141732648

struct Function_1403767C0
{
    unsigned long long nTagged;             // 0x000: an inline target's vtable, or its heap address with bit 0 set
    char aRest[0x200];                      // 0x008

    __forceinline Handler_1403767C0* Get()
    {
        return (nTagged & 1) ? (Handler_1403767C0*)(nTagged & ~1ULL) : (Handler_1403767C0*)this;
    }
};
struct Request_1403767C0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    short n18;                              // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    void* p28;                              // 0x28
};
void* sub_0000000140376DC0(void* pGame, const Request_1403767C0* pRequest, Function_1403767C0* pCallback);   // 0x0000000140376DC0

// 0x00000001403767C0
void* sub_00000001403767C0(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10)
{
    Request_1403767C0 tRequest;
    tRequest.n00 = n1;
    tRequest.n04 = n2;
    tRequest.n08 = n3;
    tRequest.n0C = n4;
    tRequest.p10 = p6;
    tRequest.n18 = n7;
    tRequest.n1C = n8;
    tRequest.n20 = n9;
    tRequest.p28 = p10;
    Function_1403767C0 tEmpty;
    tEmpty.nTagged = (unsigned long long)g_0000000141732648;
    struct { Function_1403767C0 t; Layout_1403767C0 l; } tTo;
    Function_1403767C0& tCallback = tTo.t;
    tCallback.nTagged = 1;
    if (Handler_1403767C0* pFrom = tEmpty.Get())
    {
        Layout_1403767C0& tLayout = tTo.l;
        pFrom->GetLayout(&tLayout);
        const unsigned long long nSize = tLayout.nSize;
        void* pTo;
        if (tLayout.bMovable && nSize <= sizeof(Function_1403767C0) && tLayout.nAlign <= 8)
            pTo = &tCallback;
        else
            pTo = sub_0000000140BB4BD0()->Alloc(nSize, 16);
        if (pTo != &tCallback)
            tCallback.nTagged = (unsigned long long)pTo | 1;
        pFrom->MoveTo(pTo);
    }
    void* pResult = sub_0000000140376DC0(pGame, &tRequest, &tCallback);
    if (Handler_1403767C0* pOld = tEmpty.Get())
    {
        pOld->Destroy(0);
        sub_000000014005F1C0((Tagged14005F1C0*)&tEmpty);
    }
    return pResult;
}

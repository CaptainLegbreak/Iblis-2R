// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Connection_1412BE610;
struct Target_1412BE610
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412BE610
{
    unsigned long long aWords[5];           // 0x00

    Callback_1412BE610() {}
    Callback_1412BE610(Connection_1412BE610* p);
    ~Callback_1412BE610()
    {
        Target_1412BE610* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1412BE610*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412BE610*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern void* g_000000014170C928[];   // 0x000000014170C928

struct Loop_1412BE610
{
    virtual void Slot0();
    virtual unsigned long long Post(const String_1400357E0& tName, const Callback_1412BE610& tCallback);
};
struct Queue_1412BFAC0
{
    char a[0xA0];

    void Push(const unsigned long long& tValue);   // 0x00000001412BFAC0
};
struct Connection_1412BE610
{
    char unk0x000[0x18];
    Loop_1412BE610* pLoop;                  // 0x018
    char unk0x020[0xB0];
    Queue_1412BFAC0 tPosted;                // 0x0D0
};
inline Callback_1412BE610::Callback_1412BE610(Connection_1412BE610* p)
{
    aWords[1] = reinterpret_cast<unsigned long long>(p);
    aWords[0] = (unsigned long long)g_000000014170C928;
}
// The socket went away: tells the loop, under the name of the original's method, and keeps the number that the loop gives.
// 0x00000001412BE610
void sub_00000001412BE610(Connection_1412BE610* pConnection)
{
    const unsigned long long nId = pConnection->pLoop->Post(String_1400357E0("TcpClientImpl::bsSocketDisconnected", 0x23), Callback_1412BE610(pConnection));
    pConnection->tPosted.Push(nId);
}

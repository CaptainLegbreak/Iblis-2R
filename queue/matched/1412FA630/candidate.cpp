// iblis: std:c++17
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct Text_1412FA630
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline Text_1412FA630(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline ~Text_1412FA630()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

struct WebServer_1412FA630;

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Payload_1412F4B00(void** pVtbl, WebServer_1412FA630* pServer)
    {
        *(WebServer_1412FA630**)aStorage = pServer;
        *(void***)this = pVtbl;
    }
    __forceinline ~Payload_1412F4B00()
    {
        IPayload_14007FF80* pObject = ((Slot_14007FF80*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// The two handlers' tables; each handler holds the web server.
extern void* g_0000000141715090[];   // 0x0000000141715090
extern void* g_00000001417150F0[];   // 0x00000001417150F0

struct Server_141316860
{
    bool sub_0000000141316860(const String_140C2E2D0& tHost, unsigned short nPort, const Payload_1412F4B00& tHandler);   // 0x0000000141316860
};
struct Server_141316CD0
{
    bool sub_0000000141316CD0(const String_140C2E2D0& tHost, unsigned short nPort, const Payload_1412F4B00& tHandler);   // 0x0000000141316CD0
};

struct ILock_1412FA630
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct Guard_1412FA630
{
    ILock_1412FA630* pLock;

    __forceinline Guard_1412FA630(ILock_1412FA630* p) : pLock(p) { pLock->Lock(0); }
    __forceinline ~Guard_1412FA630() { pLock->Unlock(); }
};

struct WebServer_1412FA630
{
    char unk00[0x20];
    ILock_1412FA630* pLock;                 // 0x20
    char unk28[0xA0 - 0x28];
    char tServer[0x2C0 - 0xA0];             // 0xA0
    bool bStopped;                          // 0x2B8
};

// Opens the server on the local machine: plain connections on the port, the other kind on the next one.
// 0x00000001412FA630
void sub_00000001412FA630(WebServer_1412FA630* pThis, unsigned short nPort)
{
    Guard_1412FA630 tGuard(pThis->pLock);
    if (!pThis->bStopped)
    {
        {
            Payload_1412F4B00 tHandler(g_0000000141715090, pThis);
            Text_1412FA630 tHost("127.0.0.1", 9);
            ((Server_141316860*)pThis->tServer)->sub_0000000141316860((const String_140C2E2D0&)tHost, nPort, tHandler);
        }
        {
            Payload_1412F4B00 tHandler(g_00000001417150F0, pThis);
            int nSecond;
            if (nPort)
                nSecond = nPort + 1;
            else
                nSecond = 0;
            Text_1412FA630 tHost("127.0.0.1", 9);
            ((Server_141316CD0*)pThis->tServer)->sub_0000000141316CD0((const String_140C2E2D0&)tHost, nSecond, tHandler);
        }
    }
}

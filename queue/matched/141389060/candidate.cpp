// iblis: std:c++17
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct Text_141389060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline Text_141389060(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline ~Text_141389060()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

struct WebServer_141389060;

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Payload_1413832F0(void** pVtbl, WebServer_141389060* pServer)
    {
        *(WebServer_141389060**)aStorage = pServer;
        *(void***)this = pVtbl;
    }
    __forceinline ~Payload_1413832F0()
    {
        IPayload_14008F8C0* pObject = ((Slot_14008F8C0*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

// The two handlers' tables; each handler holds the web server.
extern void* g_0000000141801F28[];   // 0x0000000141801F28
extern void* g_00000001418020B8[];   // 0x00000001418020B8

struct Server_1413A55A0
{
    bool sub_00000001413A55A0(const String_140CA9E50& tHost, unsigned short nPort, const Payload_1413832F0& tHandler);   // 0x00000001413A55A0
};
struct Server_1413A5A10
{
    bool sub_00000001413A5A10(const String_140CA9E50& tHost, unsigned short nPort, const Payload_1413832F0& tHandler);   // 0x00000001413A5A10
};

struct ILock_141389060
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct Guard_141389060
{
    ILock_141389060* pLock;

    __forceinline Guard_141389060(ILock_141389060* p) : pLock(p) { pLock->Lock(0); }
    __forceinline ~Guard_141389060() { pLock->Unlock(); }
};

struct WebServer_141389060
{
    char unk00[0x20];
    ILock_141389060* pLock;                 // 0x20
    char unk28[0xA0 - 0x28];
    char tServer[0x2B8 - 0xA0];             // 0xA0
    bool bStopped;                          // 0x2B8
};

// Opens the server on the local machine: plain connections on the port, the other kind on the next one.
// 0x0000000141389060
void sub_0000000141389060(WebServer_141389060* pThis, unsigned short nPort)
{
    Guard_141389060 tGuard(pThis->pLock);
    if (!pThis->bStopped)
    {
        {
            Payload_1413832F0 tHandler(g_0000000141801F28, pThis);
            Text_141389060 tHost("127.0.0.1", 9);
            ((Server_1413A55A0*)pThis->tServer)->sub_00000001413A55A0((const String_140CA9E50&)tHost, nPort, tHandler);
        }
        {
            Payload_1413832F0 tHandler(g_00000001418020B8, pThis);
            int nSecond;
            if (nPort)
                nSecond = nPort + 1;
            else
                nSecond = 0;
            Text_141389060 tHost("127.0.0.1", 9);
            ((Server_1413A5A10*)pThis->tServer)->sub_00000001413A5A10((const String_140CA9E50&)tHost, nSecond, tHandler);
        }
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// A string temporary: the top bit of its capacity says the storage is not owned.
struct Text_140C01BE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    Text_140C01BE0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    ~Text_140C01BE0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// The same string held by value: a negative capacity means the storage is not owned.
struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_000000014005D060(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    ~String_000000014005D060()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// What is sent: a text, the sender's name, a kind and two of the sender's values.
struct Request_140C01BE0
{
    String_000000014005D060 sText;          // 0x00
    String_000000014005D060 sName;          // 0x28
    int nKind;                              // 0x50
    void* pFirst;                           // 0x58
    void* pSecond;                          // 0x60

    Request_140C01BE0(const Text_140C01BE0& tText, const String_000000014005D060& tName, void* p1, void* p2)
        : sText(tText.pData, tText.nSize), sName(tName.pData, tName.nSize), nKind(1), pFirst(p1), pSecond(p2)
    {
    }
};

struct Target_140C01BE0
{
    virtual void Destroy(int bFree);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern const char g_000000014178C8F8[];   // 0x000000014178C8F8

// A callable with no captures, kept inline behind its vtable.
struct Callback_140C01BE0
{
    unsigned long long aWords[5];

    Callback_140C01BE0() { aWords[0] = (unsigned long long)g_000000014178C8F8; }
    ~Callback_140C01BE0()
    {
        Target_140C01BE0* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_140C01BE0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_140C01BE0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Queue_140C56050
{
    void sub_0000000140C56050(Request_140C01BE0& tRequest, Callback_140C01BE0 tCallback);   // 0x0000000140C56050
};
struct Registry_140C062C0
{
    char _unk0x00[0x5089B0];
    Queue_140C56050 tQueue;                 // 0x5089B0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Sender_140C01BE0
{
    String_000000014005D060 sName;          // 0x000
    char _unk0x28[0x118 - 0x28];
    void* p118;                             // 0x118
    void* p120;                             // 0x120

    void sub_0000000140C01BE0();
};

// Sends a kind-1 request with an empty text and this sender's name to the registry's queue.
// 0x0000000140C01BE0
void Sender_140C01BE0::sub_0000000140C01BE0()
{
    void* pSecond = p120;
    void* pFirst = p118;
    Request_140C01BE0 tRequest(Text_140C01BE0(g_00000001415F6C40, 0), sName, pFirst, pSecond);
    Queue_140C56050* pQueue = &sub_0000000140C062C0()->tQueue;
    pQueue->sub_0000000140C56050(tRequest, Callback_140C01BE0());
}

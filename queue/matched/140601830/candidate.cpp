
struct Owner_162490;
int sub_0000000140136200(Owner_162490*, int); // 0x0000000140136200
struct Meta_1620A0
{
    char pad0[0x18];
    unsigned int id;
};
struct Node_1620A0
{
    Node_1620A0* next;
    int key;
    unsigned int padC;
    Meta_1620A0* meta;
};
struct Channel_1620A0
{
    unsigned long long count;
    Node_1620A0** buckets;
    char rest[0x1B8];
};
struct Owner_1620A0
{
    char pad0[0x40];
    Channel_1620A0 channels[1];
};
// Non-original observed forward hash iterator and channel stride456 prefix.
struct Iterator_1620A0
{
    Node_1620A0* node;
    Node_1620A0 **slot, **end;
    Iterator_1620A0(Node_1620A0** first, Node_1620A0** last) : node(*first), slot(first), end(last) { if (!(node > 0)) { for (++slot; slot < end; ++slot) { node = *slot; if (node) break; } } }
    __forceinline void Skip() { for (++slot; slot < end; ++slot) { node = *slot; if (node) break; } }
    Iterator_1620A0& operator++()
    {
        if (node > 0)
            node = node->next;
        if (!node)
        {
            for (++slot; slot < end; ++slot)
            {
                node = *slot;
                if (node)
                    break;
            }
        }
        return *this;
    }
    Iterator_1620A0 operator++(int)
    {
        auto previous = *this;
        ++*this;
        return previous;
    }
    explicit operator bool() const
    {
        return node != nullptr;
    }
};
// sub_0000000140135E60: its solved definition, kept as a call (noinline) so the compiler sees which registers it leaves alone, as the link-time build did.
// 0x0000000140135E60
static __declspec(noinline) int sub_0000000140135E60(Owner_1620A0* p, unsigned int channel, unsigned int id)
{
    int key = 0;
    auto& map = p->channels[channel];
    if (map.buckets)
    {
        Iterator_1620A0 it(map.buckets, map.buckets + map.count);
        for (; it; it++)
        {
            if (id == it.node->meta->id)
            {
                key = it.node->key;
                break;
            }
        }
    }
    return sub_0000000140136200((Owner_162490*)p, key);
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0

struct Initializer_000000014012C910
{
    Initializer_000000014012C910()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs the string this copies into is this unit's own type

struct Registry_140601830
{
    struct Group
    {
        char aUnk00[0x68];
        int nKey;                           // 0x68
        char aUnk6C[0x1C8 - 0x6C];
    };
    Group aGroups[1];
};
extern Registry_140601830 g_0000000141E99E90;   // 0x0000000141E99E90
// iblis: differs the registry of input bindings, by its layout
extern int g_PlayerIndex;   // 0x0000000141DD2314
int sub_0000000140136200(Registry_140601830* pRegistry, int nKey);   // 0x0000000140136200
// iblis: differs the owner is the registry this unit lays out

struct StringView_140601830
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A string with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_140601830
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140601830(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    ~String_140601830()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Request_140601830
{
    struct Ids { int nId; int nBaseId; } tIds = {};  // 0x00
    int nKind = 0;                          // 0x08
    String_140601830 sName;                 // 0x10
    void* p38 = nullptr;                    // 0x38

    __forceinline Request_140601830(int nValue, bool bBase, const String_140601830& sText)
        : sName(sText.pData, sText.nSize)
    {
        static Initializer_000000014012C910 s_tInit;
        const unsigned int nGroup = g_PlayerIndex;
        const int nFound = sub_0000000140135E60(reinterpret_cast<Owner_1620A0*>(&g_0000000141E99E90), nGroup, nValue);
        if (bBase)
        {
            tIds.nId = sub_0000000140136200(&g_0000000141E99E90, g_0000000141E99E90.aGroups[nGroup].nKey);
            tIds.nBaseId = nFound;
            nKind = 2;
        }
        else
        {
            tIds.nId = nFound;
            nKind = 1;
        }
    }
};

struct Handler_140601830;
struct KeyStrc;
struct Owner_1406019B0
{
    void sub_00000001406019B0(const KeyStrc* pKey);   // 0x00000001406019B0
};

// Sends the request for the value, without a name.
// 0x0000000140601830
void sub_0000000140601830(Handler_140601830* pThis, int nValue)
{
    String_140601830 sName("", 0);
    Request_140601830 tRequest(nValue, true, sName);
    reinterpret_cast<Owner_1406019B0*>(pThis)->sub_00000001406019B0(reinterpret_cast<const KeyStrc*>(&tRequest));
}

// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141311330() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141311330(const Value_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141311330;
struct Registry_141311330
{
    void sub_000000014129ACC0(const Text_141311330& tName, const Text_141311330& tDescription, Value_141311330 tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141311330& tName, const Text_141311330& tDescription, double fDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_141311330& tName, const Text_141311330& tDescription, bool bDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141311330;
// A setting that is looked up by name.
struct ConfigVar_141311330
{
    State_141311330* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141311330(const Text_141311330& tName, Value_141311330 tDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned int& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const double& fDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const bool& bDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
    }
};

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
ProtoString_14132B2C0* sub_00000001406A3620();   // 0x00000001406A3620
extern void* g_0000000141723F00[];   // 0x0000000141723F00
// The protobuf messages a service's text record holds (rpc_local/v1/upnp.proto).
extern "C" void* memset(void*, int, size_t);
#pragma intrinsic(memset)
struct UPNPAttribute;
struct RepeatedPtrField
{
    UPNPAttribute** elements_;              // 0x00
    int current_size_;                      // 0x08
    int allocated_size_;                    // 0x0C
    int total_size_;                        // 0x10

    __forceinline RepeatedPtrField() : elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0) {}
    __forceinline UPNPAttribute** begin() const { return elements_; }
    __forceinline UPNPAttribute** end() const { return elements_ + current_size_; }
};
__forceinline ProtoString_14132B2C0* NewString()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Text_141311330), 16);
    return (ProtoString_14132B2C0*)(pMemory ? new (pMemory) Text_141311330() : nullptr);
}
struct Object_141398470
{
    ~Object_141398470();   // 0x00000001413984D0
    // iblis: differs called on an object whose class is known, so not through its table
};
struct UPNPService
{
    void** pVtbl;                           // 0x00
    union { Text_141311330 _unknown_fields_; };   // 0x08  freed by the destructor below
    unsigned int _has_bits_[1];             // 0x30
    int _cached_size_;                      // 0x34
    ProtoString_14132B2C0* name_;           // 0x38
    RepeatedPtrField attributes_;           // 0x40
    int type_;                              // 0x58

    __forceinline UPNPService() : pVtbl(g_0000000141723F00), _unknown_fields_()
    {
        sub_00000001406A3620();
        _cached_size_ = 0;
        _has_bits_[0] = 0;
        name_ = g_0000000141CFBD30;
        type_ = 0;
    }
    __forceinline void set_name(const Text_141311330& value)
    {
        _has_bits_[0] |= 1;
        if (name_ == g_0000000141CFBD30)
            name_ = NewString();
        if ((const Text_141311330*)name_ != &value)
            ((String_1400357E0*)name_)->assign(value.pData, value.nSize);
    }
    __forceinline void set_type(int value) { _has_bits_[0] |= 2; type_ = value; }
    __forceinline ~UPNPService() { ((Object_141398470*)this)->~Object_141398470(); }
};
struct Message_1413034C0;
struct RepeatedPtrField_1413034C0;
Message_1413034C0* sub_00000001413034C0(RepeatedPtrField_1413034C0* pField);   // 0x00000001413034C0
struct Message_140BB0690;
void sub_0000000140BB0690(Message_140BB0690* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB0690
struct Message_140BB7A90;
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
struct Item_1412D1720;
bool sub_0000000140A04420(const Item_1412D1720* pItem, String_1400357E0* pText);   // 0x0000000140A04420

// One attribute in the table: its key and value.
struct Node
{
    Node* pNext;                            // 0x00
    Text_141311330 tKey;                    // 0x08
    Text_141311330 tValue;                  // 0x30
};
struct Iterator
{
    Node** ppBucket;
    Node** ppEnd;
    Node* pNode;

    __forceinline Iterator(Node** pp, unsigned long long n) : ppBucket(pp), ppEnd(pp + n), pNode(*pp) { Skip(); }
    __forceinline void Skip() { if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        } }
    __forceinline void Next() { if (pNode) pNode = pNode->pNext; Skip(); }
};
struct ServiceInfo
{
    int nType;                              // 0x00
    Text_141311330 tName;                   // 0x08
    char a30[0x58 - 0x30];
    unsigned long long nBuckets;            // 0x58
    Node** ppBuckets;                       // 0x60

    Text_141311330 sub_00000001412FF3D0(int nTheType) const;
};

// The text record that tells others about a service: its type, name and attributes as a message.
// 0x00000001412FF3D0
Text_141311330 ServiceInfo::sub_00000001412FF3D0(int nTheType) const
{
    UPNPService tService;
    tService.set_name(tName);
    tService.set_type(nTheType);
    if (ppBuckets)
    {
        for (Iterator it(ppBuckets, nBuckets); it.pNode; it.Next())
        {
            Message_1413034C0* const pAttribute = sub_00000001413034C0((RepeatedPtrField_1413034C0*)&tService.attributes_);
            sub_0000000140BB0690((Message_140BB0690*)pAttribute, (const ProtoString_14132B2C0*)&it.pNode->tKey);
            sub_0000000140BB7A90((Message_140BB7A90*)pAttribute, (const ProtoString_14132B2C0*)&it.pNode->tValue);
        }
    }
    Text_141311330 tText;
    if (!sub_0000000140A04420((const Item_1412D1720*)&tService, (String_1400357E0*)&tText))
    {
        tText.pData[0] = 0;
        tText.nSize = 0;
    }
    return tText;
}

// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1413A0190() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_1413A0190(const Value_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_1413A0190()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_1413A0190;
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, Value_1413A0190 tDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const double& fDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const bool& bDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern void* g_0000000141810DC0[];   // 0x0000000141810DC0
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
__forceinline ProtoString_1413B9650* NewString()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Text_1413A0190), 16);
    return (ProtoString_1413B9650*)(pMemory ? new (pMemory) Text_1413A0190() : nullptr);
}
struct Object_1414272A0
{
    ~Object_1414272A0();   // 0x0000000141427300
    // iblis: differs called on an object whose class is known, so not through its table
};
struct UPNPService
{
    void** pVtbl;                           // 0x00
    union { Text_1413A0190 _unknown_fields_; };   // 0x08  freed by the destructor below
    unsigned int _has_bits_[1];             // 0x30
    int _cached_size_;                      // 0x34
    ProtoString_1413B9650* name_;           // 0x38
    RepeatedPtrField attributes_;           // 0x40
    int type_;                              // 0x58

    __forceinline UPNPService() : pVtbl(g_0000000141810DC0), _unknown_fields_()
    {
        sub_0000000140713320();
        _cached_size_ = 0;
        _has_bits_[0] = 0;
        name_ = g_0000000141DEAF58;
        type_ = 0;
    }
    __forceinline void set_name(const Text_1413A0190& value)
    {
        _has_bits_[0] |= 1;
        if (name_ == g_0000000141DEAF58)
            name_ = NewString();
        if ((const Text_1413A0190*)name_ != &value)
            ((String_140035890*)name_)->assign(value.pData, value.nSize);
    }
    __forceinline void set_type(int value) { _has_bits_[0] |= 2; type_ = value; }
    __forceinline ~UPNPService() { ((Object_1414272A0*)this)->~Object_1414272A0(); }
};
struct Message_1413923C0;
struct RepeatedPtrField_1413923C0;
Message_1413923C0* sub_00000001413923C0(RepeatedPtrField_1413923C0* pField);   // 0x00000001413923C0
struct Message_140C2B580;
void sub_0000000140C2B580(Message_140C2B580* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C2B580
struct Message_140C32A00;
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00
struct Item_14135A860;
bool sub_0000000140A7E1B0(const Item_14135A860* pItem, String_140035890* pText);   // 0x0000000140A7E1B0

// One attribute in the table: its key and value.
struct Node
{
    Node* pNext;                            // 0x00
    Text_1413A0190 tKey;                    // 0x08
    Text_1413A0190 tValue;                  // 0x30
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
    Text_1413A0190 tName;                   // 0x08
    char a30[0x58 - 0x30];
    unsigned long long nBuckets;            // 0x58
    Node** ppBuckets;                       // 0x60

    Text_1413A0190 sub_000000014138E2D0(int nTheType) const;
};

// The text record that tells others about a service: its type, name and attributes as a message.
// 0x000000014138E2D0
Text_1413A0190 ServiceInfo::sub_000000014138E2D0(int nTheType) const
{
    UPNPService tService;
    tService.set_name(tName);
    tService.set_type(nTheType);
    if (ppBuckets)
    {
        for (Iterator it(ppBuckets, nBuckets); it.pNode; it.Next())
        {
            Message_1413923C0* const pAttribute = sub_00000001413923C0((RepeatedPtrField_1413923C0*)&tService.attributes_);
            sub_0000000140C2B580((Message_140C2B580*)pAttribute, (const ProtoString_1413B9650*)&it.pNode->tKey);
            sub_0000000140C32A00((Message_140C32A00*)pAttribute, (const ProtoString_1413B9650*)&it.pNode->tValue);
        }
    }
    Text_1413A0190 tText;
    if (!sub_0000000140A7E1B0((const Item_14135A860*)&tService, (String_140035890*)&tText))
    {
        tText.pData[0] = 0;
        tText.nSize = 0;
    }
    return tText;
}

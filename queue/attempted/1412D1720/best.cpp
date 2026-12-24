#include <string.h>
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
    void clear() { pData[0] = 0; nSize = 0; }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Item_1412D1720
{
    char unk0x00[0x50];
    int nId;                                // 0x50
};
struct RepeatedPtrField_1412D1720
{
    Item_1412D1720** ppElements;           // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    struct It
    {
        Item_1412D1720** pp;
        Item_1412D1720& operator*() const { return **pp; }
        Item_1412D1720* operator->() const { return *pp; }
        It& operator++() { ++pp; return *this; }
        bool operator!=(const It& t) const { return pp != t.pp; }
    };
    It begin() const { return begin2(); }
    It end() const { return end2(); }
    It begin2() const { return It{ppElements}; }
    It end2() const { return It{ppElements + nCurrent}; }
    RepeatedPtrField_1412D1720() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedPtrField_1412D1720() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};
struct Base_1412D1720
{
    virtual void Slot0();   // 0x00000001406A2100

    ~Base_1412D1720() {}
};
struct Message_1412D1720 : Base_1412D1720
{
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    RepeatedPtrField_1412D1720 tItems;     // 0x38

    Message_1412D1720()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_1412D1720() {}
    void Slot0() override;   // 0x0000000141338490
};
bool sub_0000000140A04120(const char* pData, int nSize, Message_1412D1720* pMessage);   // 0x0000000140A04120
// iblis: differs the message is this unit's own class
bool sub_0000000140A04420(const Item_1412D1720* pItem, String_1400357E0* pText);   // 0x0000000140A04420
inline String_1400357E0 Text_1412D1720(const Item_1412D1720* pItem)
{
    String_1400357E0 tText;
    if (!sub_0000000140A04420(pItem, &tText))
        tText.clear();
    return tText;
}
struct Store_1412D1720
{
    bool sub_00000001412D1910(int nId, String_1400357E0* pText);   // 0x00000001412D1910
    String_1400357E0 sub_00000001412D1720(int nId);
};

// The text of the item with an id from the stored list, or an empty text.
// 0x00000001412D1720
String_1400357E0 Store_1412D1720::sub_00000001412D1720(int nId)
{
    String_1400357E0 tData;
    if (!sub_00000001412D1910(nId, &tData))
        return String_1400357E0();
    Message_1412D1720 tMessage;
    if (sub_0000000140A04120(tData.pData, (int)tData.nSize, &tMessage))
    {
        for (const Item_1412D1720& t : tMessage.tItems)
        {
            if (t.nId == nId)
                return Text_1412D1720(&t);
        }
    }
    return String_1400357E0();
}

#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    void clear() { pData[0] = 0; nSize = 0; }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Item_14135A860
{
    char unk0x00[0x50];
    int nId;                                // 0x50
};
struct RepeatedPtrField_14135A860
{
    Item_14135A860** ppElements;           // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    struct It
    {
        Item_14135A860** pp;
        Item_14135A860& operator*() const { return **pp; }
        Item_14135A860* operator->() const { return *pp; }
        It& operator++() { ++pp; return *this; }
        bool operator!=(const It& t) const { return pp != t.pp; }
    };
    It begin() const { return begin2(); }
    It end() const { return end2(); }
    It begin2() const { return It{ppElements}; }
    It end2() const { return It{ppElements + nCurrent}; }
    RepeatedPtrField_14135A860() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedPtrField_14135A860() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};
struct Base_14135A860
{
    virtual void Slot0();   // 0x0000000140711E00

    ~Base_14135A860() {}
};
struct Message_14135A860 : Base_14135A860
{
    String_140035890 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    RepeatedPtrField_14135A860 tItems;     // 0x38

    Message_14135A860()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_14135A860() {}
    void Slot0() override;   // 0x00000001413C68E0
};
bool sub_0000000140A7DEB0(const char* pData, int nSize, Message_14135A860* pMessage);   // 0x0000000140A7DEB0
// iblis: differs the message is this unit's own class
bool sub_0000000140A7E1B0(const Item_14135A860* pItem, String_140035890* pText);   // 0x0000000140A7E1B0
inline String_140035890 Text_14135A860(const Item_14135A860* pItem)
{
    String_140035890 tText;
    if (!sub_0000000140A7E1B0(pItem, &tText))
        tText.clear();
    return tText;
}
struct Store_14135A860
{
    bool sub_000000014135AA30(int nId, String_140035890* pText);   // 0x000000014135AA30
    String_140035890 sub_000000014135A860(int nId);
};

// The text of the item with an id from the stored list, or an empty text.
// 0x000000014135A860
String_140035890 Store_14135A860::sub_000000014135A860(int nId)
{
    String_140035890 tData;
    if (!sub_000000014135AA30(nId, &tData))
        return String_140035890();
    Message_14135A860 tMessage;
    if (sub_0000000140A7DEB0(tData.pData, (int)tData.nSize, &tMessage))
    {
        for (const Item_14135A860& t : tMessage.tItems)
        {
            if (t.nId == nId)
                return Text_14135A860(&t);
        }
    }
    return String_140035890();
}

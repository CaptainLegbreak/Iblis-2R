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

// The empty text's string: the capacity's top bit marks its own buffer.
struct Text_1401E0730
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    Text_1401E0730(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~Text_1401E0730()
    {
        if (!bLocal)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// The entry's name: a negative capacity marks its own buffer.
struct Name_1401E0730
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    Name_1401E0730(const Text_1401E0730& tText) { sub_000000014005CDB0((String_1400357E0*)this, tText.pData, tText.nSize); }
    ~Name_1401E0730()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct KeyStrc
{
    int aValues[2];                         // 0x00
    int nCount;                             // 0x08
};

__forceinline KeyStrc MakeKey_1401E0730(long long nValue)
{
    KeyStrc tKey;
    *(long long*)tKey.aValues = nValue;
    tKey.nCount = 1;
    return tKey;
}

struct Entry_1401E0730
{
    KeyStrc tKey;                           // 0x00
    Name_1401E0730 tName;                   // 0x10
    long long n38;                          // 0x38

    Entry_1401E0730(int nValue, const Text_1401E0730& tText) : tKey(MakeKey_1401E0730(nValue)), tName(tText)
    {
        n38 = 0;
    }
};

struct Widget;
void sub_00000001401B1520();   // 0x00000001401B1520
Widget* sub_0000000140156960();   // 0x0000000140156960
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
class Owner_1406019B0
{
public:
    void sub_00000001406019B0(const KeyStrc* pKey);   // 0x00000001406019B0
};

struct Screen_140156960
{
    char pad000[0x440];
    Widget* pPanel;                         // 0x440
};

struct Owner_1401E0730
{
    char pad000[0x631];
    bool bExtra;                            // 0x631
};

// Refreshes the panel: shows page 2 when the extra option is on, drops the 0xE000 entry, then shows pages 4 and 10.
// 0x00000001401E0730
void sub_00000001401E0730(Owner_1401E0730* pThis)
{
    sub_00000001401B1520();
    Screen_140156960* pScreen = (Screen_140156960*)sub_0000000140156960();
    if (!pScreen)
        return;
    Widget* pPanel = pScreen->pPanel;
    if (!pPanel)
        return;
    if (pThis->bExtra)
        sub_00000001406016E0((Handler_1406016E0*)pPanel, 2);
    {
        Text_1401E0730 tText("", 0);
        Entry_1401E0730 tEntry(0xE000, tText);
        ((Owner_1406019B0*)pPanel)->sub_00000001406019B0(&tEntry.tKey);
    }
    sub_00000001406016E0((Handler_1406016E0*)pPanel, 4);
    sub_00000001406016E0((Handler_1406016E0*)pPanel, 10);
}

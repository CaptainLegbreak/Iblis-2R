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
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// The empty text's string: the capacity's top bit marks its own buffer.
struct Text_140224380
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    Text_140224380(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    ~Text_140224380()
    {
        if (!bLocal)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// The entry's name: a negative capacity marks its own buffer.
struct Name_140224380
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    Name_140224380(const Text_140224380& tText) { sub_000000014005CDA0((String_140035890*)this, tText.pData, tText.nSize); }
    ~Name_140224380()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct KeyStrc
{
    int aValues[2];                         // 0x00
    int nCount;                             // 0x08
};

__forceinline KeyStrc MakeKey_140224380(long long nValue)
{
    KeyStrc tKey;
    *(long long*)tKey.aValues = nValue;
    tKey.nCount = 1;
    return tKey;
}

struct Entry_140224380
{
    KeyStrc tKey;                           // 0x00
    Name_140224380 tName;                   // 0x10
    long long n38;                          // 0x38

    Entry_140224380(int nValue, const Text_140224380& tText) : tKey(MakeKey_140224380(nValue)), tName(tText)
    {
        n38 = 0;
    }
};

struct Widget;
void sub_00000001401F3D10();   // 0x00000001401F3D10
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
class Owner_140671260
{
public:
    void sub_0000000140671260(const KeyStrc* pKey);   // 0x0000000140671260
};

struct Screen_14018B0C0
{
    char pad000[0x440];
    Widget* pPanel;                         // 0x440
};

struct Owner_140224380
{
    char pad000[0x631];
    bool bExtra;                            // 0x631
};

// Refreshes the panel: shows page 2 when the extra option is on, drops the 0xE000 entry, then shows pages 4 and 10.
// 0x0000000140224380
void sub_0000000140224380(Owner_140224380* pThis)
{
    sub_00000001401F3D10();
    Screen_14018B0C0* pScreen = (Screen_14018B0C0*)sub_000000014018B0C0();
    if (!pScreen)
        return;
    Widget* pPanel = pScreen->pPanel;
    if (!pPanel)
        return;
    if (pThis->bExtra)
        sub_0000000140670F90((Handler_140670F90*)pPanel, 2);
    {
        Text_140224380 tText(g_00000001415F6C40, 0);
        Entry_140224380 tEntry(0xE000, tText);
        ((Owner_140671260*)pPanel)->sub_0000000140671260(&tEntry.tKey);
    }
    sub_0000000140670F90((Handler_140670F90*)pPanel, 4);
    sub_0000000140670F90((Handler_140670F90*)pPanel, 10);
}

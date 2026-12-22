#include <string.h>

struct Widget;
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Setting_00000001400A4060;
struct Object_1408241E0;
struct sub_0000000140823E40_Pipe;


struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
long long sub_00000001406C5290();   // 0x00000001406C5290
// iblis: differs this caller uses the value it leaves
Setting_00000001400A4060* sub_00000001400A55E0();   // 0x00000001400A55E0
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs this caller uses the value it leaves
Setting_00000001400A4060* sub_00000001400A46A0();   // 0x00000001400A46A0
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0

struct String_140035890
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10  top bit: pData is the local buffer
    char aBuffer[16];             // 0x18

    String_140035890() = default;
    __forceinline String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Item_140CE3560
{
    char pad000[0x7A0];
    String_140035890 tText; // 0x7A0
    char pad7C8[0x90E - 0x7C8];
    bool bHasSelection;   // 0x90E
    bool bSelectionValid; // 0x90F
    char pad910[8];
    String_140035890 tSelection; // 0x918

    String_140035890 GetText() const
    {
        const String_140035890* p;
        if (!bHasSelection || (p = &tSelection, !bSelectionValid))
            p = &tText;
        return *p;
    }
};

struct Text_140CE3560
{
    const char* pText;
    unsigned long long nLength;
};

struct Element_140CE3560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual long long Slot11();
};

struct ICallback_140CE3560
{
    virtual void Slot0();
    virtual void Invoke(Widget* pRoot);
};

struct Slot_140CE3560
{
    unsigned long long nValue;

    ICallback_140CE3560* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_140CE3560*)(nValue & ~1ull) : (ICallback_140CE3560*)this;
    }
};

struct Binding_140CE3560
{
    char aUnk00[0x18];
    const char* szName;             // 0x18
    char aUnk20[0x20];
    Slot_140CE3560 tFirst;          // 0x40
    char aUnk48[0x20];
    Slot_140CE3560 tSecond;         // 0x68
};

// 0x0000000140CE3560
bool sub_0000000140CE3560(Binding_140CE3560* pThis, Widget* pRoot)
{
    bool bResult = false;
    Widget* pWidget = UI_FindDescendantByName(pRoot, pThis->szName);
    if (pWidget)
    {
        long long nType = sub_00000001406C5290();
        for (long long p = ((Element_140CE3560*)pWidget)->Slot11(); p; p = *(long long*)(p + 0x10))
        {
            if (p == nType)
                goto Found;
        }
    }
    pWidget = nullptr;
Found:
    if (pWidget)
    {
        if (!sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_00000001400A55E0()))
        {
            char* pSetting = (char*)sub_00000001400A46A0();
            Item_140CE3560* pItem = (Item_140CE3560*)pWidget;
            String_140035890 tText = *reinterpret_cast<const String_140035890*>(reinterpret_cast<const char*>(pItem) + (!pItem->bHasSelection || !pItem->bSelectionValid ? 0x7A0ull : 0x918ull));
            unsigned long long nFull = strlen(tText.pData);
            unsigned long long nLength = nFull < 31 ? nFull : 31;
            memcpy(pSetting + 0x10, tText.pData, nLength);
            pSetting[0x10 + nLength] = 0;
            bResult = true;
            if (((char*)pRoot)[0x1a1])
                sub_00000001408241E0((Object_1408241E0*)pSetting);
        }
        pThis->tFirst.Get()->Invoke(pRoot);
        pThis->tSecond.Get()->Invoke(pRoot);

    }
    return bResult;
}

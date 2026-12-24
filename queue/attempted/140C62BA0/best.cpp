#include <string.h>

struct Widget;
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Setting_0000000140093760;
struct Object_1407B30C0;
struct sub_00000001407B2D20_Pipe;


struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
long long sub_00000001406559B0();   // 0x00000001406559B0
// iblis: differs this caller uses the value it leaves
Setting_0000000140093760* sub_0000000140094CE0();   // 0x0000000140094CE0
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs this caller uses the value it leaves
Setting_0000000140093760* sub_0000000140093DA0();   // 0x0000000140093DA0
void sub_00000001407B30C0(Object_1407B30C0* pThis);   // 0x00000001407B30C0

struct String_1400357E0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10  top bit: pData is the local buffer
    char aBuffer[16];             // 0x18

    String_1400357E0() = default;
    __forceinline String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Item_140C62BA0
{
    char pad000[0x7A0];
    String_1400357E0 tText; // 0x7A0
    char pad7C8[0x90E - 0x7C8];
    bool bHasSelection;   // 0x90E
    bool bSelectionValid; // 0x90F
    char pad910[8];
    String_1400357E0 tSelection; // 0x918

    String_1400357E0 GetText() const
    {
        const String_1400357E0* p;
        if (!bHasSelection || (p = &tSelection, !bSelectionValid))
            p = &tText;
        return *p;
    }
};

struct Text_140C62BA0
{
    const char* pText;
    unsigned long long nLength;
};

struct Element_140C62BA0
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

struct ICallback_140C62BA0
{
    virtual void Slot0();
    virtual void Invoke(Widget* pRoot);
};

struct Slot_140C62BA0
{
    unsigned long long nValue;

    ICallback_140C62BA0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_140C62BA0*)(nValue & ~1ull) : (ICallback_140C62BA0*)this;
    }
};

struct Binding_140C62BA0
{
    char aUnk00[0x18];
    const char* szName;             // 0x18
    char aUnk20[0x20];
    Slot_140C62BA0 tFirst;          // 0x40
    char aUnk48[0x20];
    Slot_140C62BA0 tSecond;         // 0x68
};

// 0x0000000140C62BA0
bool sub_0000000140C62BA0(Binding_140C62BA0* pThis, Widget* pRoot)
{
    bool bResult = false;
    Widget* pWidget = UI_FindDescendantByName(pRoot, pThis->szName);
    if (pWidget)
    {
        long long nType = sub_00000001406559B0();
        for (long long p = ((Element_140C62BA0*)pWidget)->Slot11(); p; p = *(long long*)(p + 0x10))
        {
            if (p == nType)
                goto Found;
        }
    }
    pWidget = nullptr;
Found:
    if (pWidget)
    {
        if (!sub_00000001407B2D20((sub_00000001407B2D20_Pipe*)sub_0000000140094CE0()))
        {
            char* pSetting = (char*)sub_0000000140093DA0();
            Item_140C62BA0* pItem = (Item_140C62BA0*)pWidget;
            String_1400357E0 tText = *reinterpret_cast<const String_1400357E0*>(reinterpret_cast<const char*>(pItem) + (!pItem->bHasSelection || !pItem->bSelectionValid ? 0x7A0ull : 0x918ull));
            unsigned long long nFull = strlen(tText.pData);
            unsigned long long nLength = nFull < 31 ? nFull : 31;
            memcpy(pSetting + 0x10, tText.pData, nLength);
            pSetting[0x10 + nLength] = 0;
            bResult = true;
            if (((char*)pRoot)[0x1a1])
                sub_00000001407B30C0((Object_1407B30C0*)pSetting);
        }
        pThis->tFirst.Get()->Invoke(pRoot);
        pThis->tSecond.Get()->Invoke(pRoot);

    }
    return bResult;
}

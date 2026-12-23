#include <new>

extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_140690FC0
{
    unsigned long long nAction;     // 0x00
    unsigned long long nTarget;     // 0x08
    void* pData;                    // 0x10
    bool bFlag;                     // 0x18
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_140690FC0* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_140690FC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1406577E0)
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// The panel that remembers which tab was open.
struct Widget_1401EFDF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Close();                   // 0x38
    char pad08[0x50 - 0x08];
    bool bActive;                           // 0x50
    char pad51[7];
    Widget_1401EFDF0** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};
struct Owner_1401F01A0 : Widget_1401EFDF0
{
    char pad68[0x168 - 0x68];
    int aValues[8];                         // 0x168
    int nCount;                             // 0x188
    char pad18C[0x1B0 - 0x18C];
    int nCurrent;                           // 0x1B0
    bool bFixed;                            // 0x1B4
    int nFixed;                             // 0x1B8
};
// Returns the index of the current value in the owner's value list, or 0 when it is not there.
__declspec(noinline)
// 0x00000001401F01A0
static int sub_00000001401F01A0(Owner_1401F01A0* pOwner)
{
    int nIndex = -1;
    for (int i = 0; i < pOwner->nCount; ++i)
    {
        if (pOwner->aValues[i] == pOwner->nCurrent)
        {
            nIndex = i;
            break;
        }
    }
    return nIndex != -1 ? nIndex : 0;
}
void sub_00000001401F0220(Owner_1401F01A0* pOwner, int nValue, bool bNow);   // 0x00000001401F0220
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_1401EF030
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_1401EF030(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_1401EF030& operator=(const OptionalInt_1401EF030& tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                Get() = tOther.Get();
            else
            {
                new (&Get()) int(tOther.Get());
                bHasValue = true;
            }
        }
        else
            bHasValue = false;
        return *this;
    }
};
extern OptionalInt_1401EF030 g_0000000141E14C38;   // 0x0000000141E14C38

// Remembers the open tab, lets go of it, asks the panel manager to close the controller overlay and closes each active child.
// 0x00000001401EFDF0
void sub_00000001401EFDF0(Owner_1401F01A0* pThis)
{
    g_0000000141E14C38 = pThis->bFixed ? pThis->nFixed : sub_00000001401F01A0(pThis);
    sub_00000001401F0220(pThis, -1, true);
    {
        Message_140690FC0 tMessage;
        unsigned long long nTarget = HashName("ClosePanel");
        unsigned long long nAction = HashName("PanelManager");
        tMessage.pData = nullptr;
        tMessage.bFlag = true;
        tMessage.nAction = nAction;
        tMessage.nTarget = nTarget;
        sub_00000001406577E0((Buffer_1406577E0*)&tMessage, "ControllerOverlay", sizeof("ControllerOverlay"));
        tMessage.bFlag = true;
        if (g_0000000141EF6910)
            g_0000000141EF6910->Post(&tMessage);
        if (tMessage.pData)
            reinterpret_cast<Allocator_140690FC0*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
    }
    for (Widget_1401EFDF0** ppChild = pThis->ppChildren, **ppEnd = pThis->ppChildren + pThis->nChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Close();
    }
}

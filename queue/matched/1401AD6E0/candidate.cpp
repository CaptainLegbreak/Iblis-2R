#include <new>

extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_140621430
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
    virtual void Post(Message_140621430* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Allocator_140621430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1405E7EA0)
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// The panel that remembers which tab was open.
struct Widget_1401AD6E0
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
    Widget_1401AD6E0** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};
struct Owner_1401ADA80 : Widget_1401AD6E0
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
// 0x00000001401ADA80
static int sub_00000001401ADA80(Owner_1401ADA80* pOwner)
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
void sub_00000001401ADB00(Owner_1401ADA80* pOwner, int nValue, bool bNow);   // 0x00000001401ADB00
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_1401AC960
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_1401AC960(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_1401AC960& operator=(const OptionalInt_1401AC960& tOther)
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
extern OptionalInt_1401AC960 g_0000000141D259B8;   // 0x0000000141D259B8

// Remembers the open tab, lets go of it, asks the panel manager to close the controller overlay and closes each active child.
// 0x00000001401AD6E0
void sub_00000001401AD6E0(Owner_1401ADA80* pThis)
{
    g_0000000141D259B8 = pThis->bFixed ? pThis->nFixed : sub_00000001401ADA80(pThis);
    sub_00000001401ADB00(pThis, -1, true);
    {
        Message_140621430 tMessage;
        unsigned long long nTarget = HashName("ClosePanel");
        unsigned long long nAction = HashName("PanelManager");
        tMessage.pData = nullptr;
        tMessage.bFlag = true;
        tMessage.nAction = nAction;
        tMessage.nTarget = nTarget;
        sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, "ControllerOverlay", sizeof("ControllerOverlay"));
        tMessage.bFlag = true;
        if (g_0000000141E076A8)
            g_0000000141E076A8->Post(&tMessage);
        if (tMessage.pData)
            reinterpret_cast<Allocator_140621430*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
    }
    for (Widget_1401AD6E0** ppChild = pThis->ppChildren, **ppEnd = pThis->ppChildren + pThis->nChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Close();
    }
}

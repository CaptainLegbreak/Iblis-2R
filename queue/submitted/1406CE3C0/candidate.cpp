// Handles Ctrl+M: flips the toggle that sub_140823E40 reports, refreshes, and passes the new state on. Returns whether it handled the key.

extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);

struct KeyEvent_1406CE3C0
{
    char aUnk00[0x10];
    int nKey;                               // 0x10
};

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170510();   // 0x0000000140170510
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs this caller reads the result as the current state; the definition is recovered as void(Pipe*)
struct Function_140824160
{
    virtual void Slot0();
    virtual int Call(int* pValue);          // 0x08
};

// Holds a callable either inline or, with bit 0 of the first word set, as a pointer to one kept elsewhere.
struct Holder_140824160
{
    union
    {
        unsigned long long nWord;           // 0x00
        unsigned char nTag;                 // 0x00, bit 0
    };
    char aStorage[0x20];                    // 0x08, 0x28 bytes in all
};

inline Function_140824160* GetFunction_140824160(Holder_140824160* pHolder)
{
    if (pHolder->nTag & 1)
        pHolder = reinterpret_cast<Holder_140824160*>(pHolder->nWord & ~static_cast<unsigned long long>(1));
    return reinterpret_cast<Function_140824160*>(pHolder);
}

struct Object_140824160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // 0x10

    char aUnk08[0x0C - 0x08];
    int nValue;                             // 0x0C
    char aUnk10[0xC8 - 0x10];
    Holder_140824160 tSecond;               // 0xC8
    Holder_140824160 tFirst;                // 0xF0
};

__declspec(noalias) void sub_00000001408241E0(Object_140824160* pObject);   // 0x00000001408241E0
// iblis: differs takes the object whose two callables it runs; the other unit names that object Object_0A79E0

// Passes nInput through the first callable and its result through the second, stores the result, updates the
// object and finishes with sub_00000001408241E0.
// 0x0000000140824160
static __declspec(noinline) void sub_0000000140824160(Object_140824160* pObject, int nInput)
{ int c_nInput = nInput; int& l_nInput = c_nInput;
    Holder_140824160* pSecond = &pObject->tSecond;
    int nFirst = GetFunction_140824160(&pObject->tFirst)->Call(&l_nInput);
    pObject->nValue = GetFunction_140824160(pSecond)->Call(&nFirst);
    pObject->Update();
    sub_00000001408241E0(pObject);
}

void sub_00000001407CC450(int nValue);   // 0x00000001407CC450
void sub_000000014014C8E0(bool bFlag);   // 0x000000014014C8E0

inline void SetEnabled(void* p, bool b) { sub_0000000140824160((Object_140824160*)p, b); }
// 0x00000001406CE3C0
bool sub_00000001406CE3C0(KeyEvent_1406CE3C0* pEvent)
{
    if (pEvent->nKey == 0x4D && ((unsigned int)GetKeyState(0x11) >> 15 & 1))
    {
        bool bEnable = sub_0000000140823E40(sub_0000000140170510()) == 0;
        SetEnabled(sub_0000000140170510(), bEnable);
        sub_00000001407CC450(1);
        sub_000000014014C8E0(bEnable);
        return true;
    }
    return false;
}

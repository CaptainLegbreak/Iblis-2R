// Handles an input message: on a KeyDown or KeyUp for key 0x20 (space) with no modifier flag, records whether the key
// is down and takes the matching value (down or up); then passes the message to the base handler.
template <class T> struct OneMember { T v; };
typedef unsigned long long U64;
U64 sub_000000014005FAB0(const char* szText, U64 nSeed);   // 0x000000014005FAB0

struct Widget;
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0

struct KeyData_140CCC490
{
    char _unk0x00[0x10];
    int nKey;                               // 0x10
    char _unk0x14;
    bool bModified;                         // 0x15
};

struct Message_140CCC490
{
    U64 target;                             // 0x00
    U64 action;                             // 0x08
    KeyData_140CCC490* data;                // 0x10
};

struct Panel_140CCC490
{
    char _unk0x000[0xC4];
    float fUpValue;                         // 0x0C4
    float fDownValue;                       // 0x0C8
    char _unk0x0CC[0xBC];
    bool bKeyDown;                          // 0x188
    char _unk0x189[3];
    float fValue;                           // 0x18C
};

// 0x0000000140CCC490
void sub_0000000140CCC490(Panel_140CCC490* pThis, Message_140CCC490* pMessage)
{
    if (pMessage->target == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull))
    {
        OneMember<U64> nKeyDown = { sub_000000014005FAB0("eyDown", 0xaf64064c860233eaull) };
        U64 nAction = pMessage->action;
        const U64& nActionRef = nAction;
        if (nActionRef == nKeyDown.v || nActionRef == sub_000000014005FAB0("eyUp", 0xaf64064c860233eaull))
        {
            KeyData_140CCC490* pData = pMessage->data;
            if (pData->nKey == 0x20 && !pData->bModified)
            {
                pThis->bKeyDown = nActionRef == nKeyDown.v;
                pThis->fValue = nActionRef == nKeyDown.v ? pThis->fDownValue : pThis->fUpValue;
            }
        }
    }
    sub_00000001405F7FA0((Widget*)pThis, pMessage);
}

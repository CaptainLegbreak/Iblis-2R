void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs takes the string object as raw memory, since it is built in place inside the handler set
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0
// iblis: differs takes the callback words directly, as the copy helpers of this callable family declare it

// A callable's 0x28-byte storage; a state of 1 marks it empty before a copy.
struct Callback_1413586F0
{
    unsigned long long nState;              // 0x00
    unsigned long long aRest[4];
};

struct Handlers_1413586F0
{
    unsigned long long nId;                 // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    const char* pText;                      // 0x10
    unsigned long long nLength;             // 0x18
    char aText[0x18];                       // 0x20
    Callback_1413586F0 aCallbacks[6];       // 0x38
    bool bEnabled;                          // 0x128
};

// Copies a handler set: the id, the two values, the name and the six callbacks.
// 0x00000001413586F0
Handlers_1413586F0* sub_00000001413586F0(Handlers_1413586F0* pThis, const Handlers_1413586F0* pOther)
{
    pThis->nId = pOther->nId;
    pThis->nFirst = pOther->nFirst;
    pThis->nSecond = pOther->nSecond;
    sub_000000014005CDA0(&pThis->pText, pOther->pText, pOther->nLength);
    pThis->aCallbacks[0].nState = 1;
    sub_00000001400781C0(&pThis->aCallbacks[0].nState, &pOther->aCallbacks[0].nState);
    pThis->aCallbacks[1].nState = 1;
    sub_00000001400781C0(&pThis->aCallbacks[1].nState, &pOther->aCallbacks[1].nState);
    pThis->aCallbacks[2].nState = 1;
    sub_00000001400781C0(&pThis->aCallbacks[2].nState, &pOther->aCallbacks[2].nState);
    pThis->aCallbacks[3].nState = 1;
    sub_00000001400781C0(&pThis->aCallbacks[3].nState, &pOther->aCallbacks[3].nState);
    pThis->aCallbacks[4].nState = 1;
    sub_00000001400781C0(&pThis->aCallbacks[4].nState, &pOther->aCallbacks[4].nState);
    pThis->aCallbacks[5].nState = 1;
    sub_00000001400781C0(&pThis->aCallbacks[5].nState, &pOther->aCallbacks[5].nState);
    pThis->bEnabled = pOther->bEnabled;
    return pThis;
}

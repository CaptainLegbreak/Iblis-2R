struct Callback_141353D30;
struct MessageLite_141353D30;
struct Status_141353D30
{
    unsigned int nCode;                     // 0x0
    unsigned int nDetail;                   // 0x4
};
void sub_0000000141353D30(Callback_141353D30* pCallback, Status_141353D30 tStatus, const MessageLite_141353D30* pResponse);   // 0x0000000141353D30

struct Target_141354D90
{
    const void* pVtbl;                      // 0x00
    char aCallback[1];                      // 0x08
};

// Calls the callback that a std::function holds.
// 0x0000000141354D90
void sub_0000000141354D90(Target_141354D90* pThis, Status_141353D30& tStatus, const MessageLite_141353D30* pResponse)
{
    sub_0000000141353D30(reinterpret_cast<Callback_141353D30*>(pThis->aCallback), tStatus, pResponse);
}

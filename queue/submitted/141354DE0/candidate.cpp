struct Callback_141353880;
struct MessageLite_141353880;
struct Status_141353880
{
    unsigned int nCode;                     // 0x0
    unsigned int nDetail;                   // 0x4
};
void sub_0000000141353880(Callback_141353880* pCallback, Status_141353880 tStatus, const MessageLite_141353880* pResponse);   // 0x0000000141353880

struct Target_141354DE0
{
    const void* pVtbl;                      // 0x00
    char aCallback[1];                      // 0x08
};

// Calls the callback that a std::function holds.
// 0x0000000141354DE0
void sub_0000000141354DE0(Target_141354DE0* pThis, Status_141353880& tStatus, const MessageLite_141353880* pResponse)
{
    sub_0000000141353880(reinterpret_cast<Callback_141353880*>(pThis->aCallback), tStatus, pResponse);
}

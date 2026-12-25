struct Callback_141352F20;
struct MessageLite_141352F20;
struct Status_141352F20
{
    unsigned int nCode;                     // 0x0
    unsigned int nDetail;                   // 0x4
};
void sub_0000000141352F20(Callback_141352F20* pCallback, Status_141352F20 tStatus, const MessageLite_141352F20* pResponse);   // 0x0000000141352F20

struct Target_141354E80
{
    const void* pVtbl;                      // 0x00
    char aCallback[1];                      // 0x08
};

// Calls the callback that a std::function holds.
// 0x0000000141354E80
void sub_0000000141354E80(Target_141354E80* pThis, Status_141352F20& tStatus, const MessageLite_141352F20* pResponse)
{
    sub_0000000141352F20(reinterpret_cast<Callback_141352F20*>(pThis->aCallback), tStatus, pResponse);
}

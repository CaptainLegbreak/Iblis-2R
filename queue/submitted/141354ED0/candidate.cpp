struct Callback_141352AB0;
struct MessageLite_141352AB0;
struct Status_141352AB0
{
    unsigned int nCode;                     // 0x0
    unsigned int nDetail;                   // 0x4
};
void sub_0000000141352AB0(Callback_141352AB0* pCallback, Status_141352AB0 tStatus, const MessageLite_141352AB0* pResponse);   // 0x0000000141352AB0

struct Target_141354ED0
{
    const void* pVtbl;                      // 0x00
    char aCallback[1];                      // 0x08
};

// Calls the callback that a std::function holds.
// 0x0000000141354ED0
void sub_0000000141354ED0(Target_141354ED0* pThis, Status_141352AB0& tStatus, const MessageLite_141352AB0* pResponse)
{
    sub_0000000141352AB0(reinterpret_cast<Callback_141352AB0*>(pThis->aCallback), tStatus, pResponse);
}

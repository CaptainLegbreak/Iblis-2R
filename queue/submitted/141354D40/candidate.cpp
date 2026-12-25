struct Callback_1413541E0;
struct MessageLite_1413541E0;
struct Status_1413541E0
{
    unsigned int nCode;                     // 0x0
    unsigned int nDetail;                   // 0x4
};
void sub_00000001413541E0(Callback_1413541E0* pCallback, Status_1413541E0 tStatus, const MessageLite_1413541E0* pResponse);   // 0x00000001413541E0

struct Target_141354D40
{
    const void* pVtbl;                      // 0x00
    char aCallback[1];                      // 0x08
};

// Calls the callback that a std::function holds.
// 0x0000000141354D40
void sub_0000000141354D40(Target_141354D40* pThis, Status_1413541E0& tStatus, const MessageLite_1413541E0* pResponse)
{
    sub_00000001413541E0(reinterpret_cast<Callback_1413541E0*>(pThis->aCallback), tStatus, pResponse);
}

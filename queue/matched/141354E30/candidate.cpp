struct Callback_1413533E0;
struct IMessage_1413533E0;
struct Status_1413533E0
{
    unsigned int nCode;                     // 0x0
    unsigned int nDetail;                   // 0x4
};
void sub_00000001413533E0(Callback_1413533E0& callback, Status_1413533E0 tStatus, const IMessage_1413533E0& tMessage);   // 0x00000001413533E0

struct Target_141354E30
{
    const void* pVtbl;                      // 0x00
    char aCallback[1];                      // 0x08
};

// Calls the callback that a std::function holds.
// 0x0000000141354E30
void sub_0000000141354E30(Target_141354E30* pThis, Status_1413533E0& tStatus, const IMessage_1413533E0& tMessage)
{
    sub_00000001413533E0(*reinterpret_cast<Callback_1413533E0*>(pThis->aCallback), tStatus, tMessage);
}

// A text field's message handler: Ctrl+X and Ctrl+C key-downs while it has focus only mark the input as handled;
// every other message goes to the base handler 0x140682C70.
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int);
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xB0];bool bInputHandled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
// iblis: differs only the input-handled flag at 0xB8 is named here

struct KeyEvent_1406CD010
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int nKey;                               // 0x10
};
struct Object_140687010;
bool sub_0000000140687010(Object_140687010* p);   // 0x0000000140687010
void sub_0000000140682C70(Object_140687010* pWidget, Message* pMessage);   // 0x0000000140682C70

// 0x00000001406CD010
void sub_00000001406CD010(Object_140687010* pWidget, Message* pMessage)
{
    if (pMessage->target == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->action == sub_00000001400649B0("eyDown", 0xaf64064c860233eaull)
        && sub_0000000140687010(pWidget))
    {
        KeyEvent_1406CD010* pEvent = (KeyEvent_1406CD010*)pMessage->data;
        if ((GetKeyState(0x11) & 0x8000) && (pEvent->nKey == 'X' || pEvent->nKey == 'C'))
        {
            if (g_0000000141EF6910)
                g_0000000141EF6910->bInputHandled = true;
            return;
        }
    }
    sub_0000000140682C70(pWidget, pMessage);
}

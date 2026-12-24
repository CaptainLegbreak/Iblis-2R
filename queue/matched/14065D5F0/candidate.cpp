// A text field's message handler: Ctrl+X and Ctrl+C key-downs while it has focus only mark the input as handled;
// every other message goes to the base handler 0x1406132C0.
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int);
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xB0];bool bInputHandled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8

struct KeyEvent_14065D5F0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int nKey;                               // 0x10
};
struct Object_140617630;
bool sub_0000000140617630(Object_140617630* p);   // 0x0000000140617630
void sub_00000001406132C0(Object_140617630* pWidget, Message* pMessage);   // 0x00000001406132C0

// 0x000000014065D5F0
void sub_000000014065D5F0(Object_140617630* pWidget, Message* pMessage)
{
    if (pMessage->target == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->action == sub_000000014005FAB0("eyDown", 0xaf64064c860233eaull)
        && sub_0000000140617630(pWidget))
    {
        KeyEvent_14065D5F0* pEvent = (KeyEvent_14065D5F0*)pMessage->data;
        if ((GetKeyState(0x11) & 0x8000) && (pEvent->nKey == 'X' || pEvent->nKey == 'C'))
        {
            if (g_0000000141E076A8)
                g_0000000141E076A8->bInputHandled = true;
            return;
        }
    }
    sub_00000001406132C0(pWidget, pMessage);
}

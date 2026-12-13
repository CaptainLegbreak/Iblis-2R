// Handles Ctrl+M: flips the toggle that sub_140823E40 reports, refreshes, and passes the new state on. Returns whether it handled the key.

extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);

struct KeyEvent_1406CE3C0
{
    char aUnk00[0x10];
    int nKey;                               // 0x10
};

void* sub_0000000140170510();   // 0x0000000140170510
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs this caller reads the result as the current state; the definition is recovered as void(Pipe*)
void sub_0000000140824160(void* pObject, bool bFlag);   // 0x0000000140824160
void sub_00000001407CC450(int nValue);   // 0x00000001407CC450
void sub_000000014014C8E0(bool bFlag);   // 0x000000014014C8E0

// 0x00000001406CE3C0
bool sub_00000001406CE3C0(KeyEvent_1406CE3C0* pEvent)
{
    if (pEvent->nKey == 0x4D && (GetKeyState(0x11) & 0x8000))
    {
        bool bEnable = sub_0000000140823E40(sub_0000000140170510()) == 0;
        sub_0000000140824160(sub_0000000140170510(), bEnable);
        sub_00000001407CC450(1);
        sub_000000014014C8E0(bEnable);
        return true;
    }
    return false;
}

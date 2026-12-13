extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);

// The slot is taken as GetKeyState: the same slot reads VK_NUMLOCK and keeps the whole value (toggle bit), which only GetKeyState reports.
// Returns the held modifier keys as flags: 1 shift, 2 control, 4 alt, 8 either Windows key.
// 0x0000000140BB6A30
unsigned int sub_0000000140BB6A30()
{
    unsigned int nFlags = (GetKeyState(0x10) & 0x8000) ? 1 : 0;
    nFlags |= (GetKeyState(0x11) & 0x8000) ? 2 : 0;
    nFlags |= (GetKeyState(0x12) & 0x8000) ? 4 : 0;
    return nFlags | ((((unsigned int)GetKeyState(0x5B) & 0x8000) || ((unsigned int)GetKeyState(0x5C) & 0x8000)) ? 8 : 0);
}

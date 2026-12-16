// The slot is taken as GetKeyState: it is asked for a virtual key and only its high (key down) bit is read.
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);

// Reports whether a hotkey is held: the low 12 bits are the virtual key, and the top bits name a modifier
// (0x1000 shift, 0x2000 control, 0x4000 alt) that must be held too.
// 0x0000000140CBBE80
bool sub_0000000140CBBE80(void* pThis, unsigned short nHotkey)
{
    unsigned int nKey = nHotkey;
    if (!nKey)
        return false;
    if (nHotkey & 0xF000)
    {
        int nModifier;
        switch (nKey & 0xF000)
        {
        case 0x1000: nModifier = 0x10; break;
        case 0x2000: nModifier = 0x11; break;
        case 0x4000: nModifier = 0x12; break;
        default: nModifier = 0xFFFF; break;
        }
        if (!((unsigned int)GetKeyState(nModifier) & 0x8000))
            return false;
        if (!((unsigned int)GetKeyState(nKey & 0xFFF) & 0x8000))
            return false;
        return true;
    }
    return ((unsigned int)GetKeyState(nKey) >> 15) & 1;
}

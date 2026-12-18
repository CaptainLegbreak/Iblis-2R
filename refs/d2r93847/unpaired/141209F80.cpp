// Storm input: the virtual-key code for a scan code (MapVirtualKeyW with MAPVK_VSC_TO_VK_EX).

extern "C" __declspec(dllimport) unsigned int __stdcall MapVirtualKeyW(unsigned int uCode, unsigned int uMapType);

// 0x0000000141209F80
int sub_0000000141209F80(unsigned int nScanCode)
{
    return static_cast<unsigned short>(MapVirtualKeyW(nScanCode, 2));
}

// Written from the disassembly.

// The runtime's forwarder to GetStringTypeW (called by iswctype; _Getwctype and _Getwctypes use the same import slot
// with GetStringTypeW's arguments: CT_CTYPE1, the string, its length, the result).
extern "C" __declspec(dllimport) int __stdcall GetStringTypeW(unsigned long dwInfoType, const wchar_t* lpSrcStr, int cchSrc, unsigned short* lpCharType);

// 0x00000001415A2180
int sub_00000001415A2180(unsigned long dwInfoType, const wchar_t* lpSrcStr, int cchSrc, unsigned short* lpCharType)
{
    return GetStringTypeW(dwInfoType, lpSrcStr, cchSrc, lpCharType);
}

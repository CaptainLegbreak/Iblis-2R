// Ported from D2R 93847 0x0000000141097D20 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// GetVersionExW as an NTSTATUS: STATUS_SUCCESS, or STATUS_UNSUCCESSFUL (0xC0000001) when it fails.

extern "C" __declspec(dllimport) int __stdcall GetVersionExW(void* pVersionInformation);

// 0x0000000140A16380
long sub_0000000140A16380(void* pVersionInformation)
{
    return GetVersionExW(pVersionInformation) ? 0 : 0xC0000001;
}

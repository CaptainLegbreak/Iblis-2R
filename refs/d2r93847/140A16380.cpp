// GetVersionExW as an NTSTATUS: STATUS_SUCCESS, or STATUS_UNSUCCESSFUL (0xC0000001) when it fails.

extern "C" __declspec(dllimport) int __stdcall GetVersionExW(void* pVersionInformation);

// 0x0000000141097D20
long sub_0000000141097D20(void* pVersionInformation)
{
    return GetVersionExW(pVersionInformation) ? 0 : 0xC0000001;
}

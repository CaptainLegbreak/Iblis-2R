extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

[[noreturn]] void sub_000000014132BCF0(long hr);   // 0x000000014132BCF0

// Raises the calling thread's last Windows error as an HRESULT.
// 0x0000000141504630
[[noreturn]] void sub_0000000141504630()
{
    long hr = (long)GetLastError();
    if (hr > 0)
    {
        hr = (long)((hr & 0x0000FFFF) | 0x80070000);
    }
    sub_000000014132BCF0(hr);
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

[[noreturn]] void sub_00000001412A5740(long hr);   // 0x00000001412A5740

// Raises the calling thread's last Windows error as an HRESULT.
// 0x0000000141475FF0
[[noreturn]] void sub_0000000141475FF0()
{
    long hr = (long)GetLastError();
    if (hr > 0)
    {
        hr = (long)((hr & 0x0000FFFF) | 0x80070000);
    }
    sub_00000001412A5740(hr);
}

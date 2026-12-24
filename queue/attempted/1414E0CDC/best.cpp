// _RTC_Terminate: calls every non-null function between the two table bounds (the table is empty here).
typedef void (__cdecl* _PVFV)();
extern "C" _PVFV const __rtc_taa[];   // 0x000000014173FF60
extern "C" _PVFV const __rtc_tzz[];   // 0x000000014173FF60

// 0x00000001414E0CDC
extern "C" void __cdecl _RTC_Terminate()
{
    for (const _PVFV* pEntry = __rtc_taa; pEntry < __rtc_tzz; ++pEntry)
    {
        if (*pEntry)
            (**pEntry)();
    }
}

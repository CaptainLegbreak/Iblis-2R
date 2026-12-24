// _RTC_Initialize: calls every non-null function between the two table bounds (the table is empty here).
typedef void (__cdecl* _PVFV)();
extern "C" _PVFV const __rtc_iaa[];   // 0x000000014173FF50
extern "C" _PVFV const __rtc_izz[];   // 0x000000014173FF50

// 0x00000001414E0CA0
extern "C" void __cdecl _RTC_Initialize()
{
    for (const _PVFV* pEntry = __rtc_iaa; pEntry < __rtc_izz; ++pEntry)
    {
        if (*pEntry)
            (**pEntry)();
    }
}

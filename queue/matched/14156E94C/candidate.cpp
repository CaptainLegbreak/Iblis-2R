extern "C" void __stdcall __dyn_tls_init(void* hModule, unsigned long nReason, void* pReserved);

// 0x000000014156E94C
extern "C" void __cdecl __dyn_tls_on_demand_init() noexcept
{
    __dyn_tls_init(0, 2, 0);
}

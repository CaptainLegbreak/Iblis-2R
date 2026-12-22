struct ThreadState_14005A540
{
    ThreadState_14005A540();
    bool bValue;
};

extern "C" __declspec(thread)
bool __tls_guard;   // 0x000000014182CC8C
extern "C" void __dyn_tls_on_demand_init() noexcept;   // 0x000000014156E94C
extern thread_local ThreadState_14005A540 g_000000014182DE60;   // 0x000000014182DE60

// 0x000000014005A540
void sub_000000014005A540()
{
    g_000000014182DE60.bValue = false;
}

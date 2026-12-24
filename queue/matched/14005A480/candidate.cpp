struct ThreadState_14005A480
{
    ThreadState_14005A480();
    int nValue;
};

extern "C" __declspec(thread)
bool __tls_guard;   // 0x000000014182CC8C
extern "C" void __dyn_tls_on_demand_init() noexcept;   // 0x00000001414E030C
extern thread_local ThreadState_14005A480 g_000000014182DE64;   // 0x000000014182DE64

// 0x000000014005A480
void sub_000000014005A480()
{
    g_000000014182DE64.nValue = 0;
}

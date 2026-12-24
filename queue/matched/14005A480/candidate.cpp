struct ThreadState_14005A480
{
    ThreadState_14005A480();
    int nValue;
};

extern "C" __declspec(thread)
bool __tls_guard;   // 0x000000014173FF8C
extern "C" void __dyn_tls_on_demand_init() noexcept;   // 0x00000001414E030C
extern thread_local ThreadState_14005A480 g_0000000141741164;   // 0x0000000141741164

// 0x000000014005A480
void sub_000000014005A480()
{
    g_0000000141741164.nValue = 0;
}

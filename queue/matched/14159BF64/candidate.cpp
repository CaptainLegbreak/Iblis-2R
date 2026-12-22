struct __acrt_ptd;
extern __acrt_ptd* __acrt_getptd(); // 0x00000001415960D4
extern char g_0000000141D66E38[]; // 0x0000000141D66E38
void update_thread_multibyte_data_internal(__acrt_ptd*, char*); // 0x000000014159BE4C
// 0x000000014159BF64
void __acrt_update_thread_multibyte_data()
{
    update_thread_multibyte_data_internal(__acrt_getptd(), g_0000000141D66E38);
}

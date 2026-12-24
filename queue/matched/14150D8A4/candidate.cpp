struct __acrt_ptd;
extern __acrt_ptd* __acrt_getptd(); // 0x0000000141507A14
extern char g_0000000141C77C30[]; // 0x0000000141C77C30
void update_thread_multibyte_data_internal(__acrt_ptd*, char*); // 0x000000014150D78C
// 0x000000014150D8A4
void __acrt_update_thread_multibyte_data()
{
    update_thread_multibyte_data_internal(__acrt_getptd(), g_0000000141C77C30);
}

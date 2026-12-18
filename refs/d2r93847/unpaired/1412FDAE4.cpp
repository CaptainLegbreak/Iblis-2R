// UCRT __acrt_update_locale_info family: refreshes the per-thread __crt_multibyte_data pointer when it is not the current
// global one (0x1435B5868) and the thread has no own locale (ptd +0x3A8 against __globallocalestatus 0x1429CBEF0).
// From the UCRT source (locale_update.cpp).

struct __crt_multibyte_data;

struct __acrt_ptd
{
    char _unk0x000[0x3A8];
    int _own_locale;                                 // +0x3A8
};

extern __crt_multibyte_data* g_00000001435B5868;   // 0x00000001435B5868
extern int g_00000001429CBEF0;   // 0x00000001429CBEF0
extern "C" __crt_multibyte_data* __cdecl __acrt_update_thread_multibyte_data();

// 0x00000001412FDAE4
extern "C" void __cdecl sub_00000001412FDAE4(__acrt_ptd* pPtd, __crt_multibyte_data** ppData)
{
    if (*ppData != g_00000001435B5868 && (pPtd->_own_locale & g_00000001429CBEF0) == 0)
    {
        *ppData = __acrt_update_thread_multibyte_data();
    }
}

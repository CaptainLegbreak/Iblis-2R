// UCRT __acrt_update_locale_info family: refreshes the per-thread __crt_locale_data pointer when it is not the current
// global one (0x1435B5250) and the thread has no own locale (ptd +0x3A8 against __globallocalestatus 0x1429CBEF0).
// From the UCRT source (locale_update.cpp).

struct __crt_locale_data;

struct __acrt_ptd
{
    char _unk0x000[0x3A8];
    int _own_locale;                                 // +0x3A8
};

extern __crt_locale_data* g_00000001435B5250;   // 0x00000001435B5250
extern int g_00000001429CBEF0;   // 0x00000001429CBEF0
extern "C" __crt_locale_data* __cdecl __acrt_update_thread_locale_data();

// 0x00000001412FDAB0
extern "C" void __cdecl sub_00000001412FDAB0(__acrt_ptd* pPtd, __crt_locale_data** ppData)
{
    if (*ppData != g_00000001435B5250 && (pPtd->_own_locale & g_00000001429CBEF0) == 0)
    {
        *ppData = __acrt_update_thread_locale_data();
    }
}

typedef void (*Callback_141538DB0)(float fValue, void* pData);
struct Slots_141538DB0 { void* pad[2]; Callback_141538DB0 pCallback; };
__declspec(thread) Slots_141538DB0 t_tSlots_141538DB0;

// 0x0000000141538DB0
void sub_0000000141538DB0(float fValue, void* pData)
{
    Callback_141538DB0 pCallback = t_tSlots_141538DB0.pCallback;
    if (pCallback)
        pCallback(fValue, pData);
}

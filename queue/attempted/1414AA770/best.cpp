typedef void (*Callback_1414AA770)(float fValue, void* pData);
struct Slots_1414AA770 { void* pad[2]; Callback_1414AA770 pCallback; };
__declspec(thread) Slots_1414AA770 t_tSlots_1414AA770;

// 0x00000001414AA770
void sub_00000001414AA770(float fValue, void* pData)
{
    Callback_1414AA770 pCallback = t_tSlots_1414AA770.pCallback;
    if (pCallback)
        pCallback(fValue, pData);
}

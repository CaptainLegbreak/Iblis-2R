// 0x0000000141295FB0  passes a value to the current context's handler

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Object_1412959D0;
Object_1412959D0* sub_00000001412959D0();   // 0x00000001412959D0
void sub_00000001412958B0(void* pContext, void* pValue);   // 0x00000001412958B0

// 0x0000000141295FB0
void sub_0000000141295FB0(void* pValue)
{
    ((void*)sub_00000001412959D0());
    if ((*(void* volatile*)&g_0000000141DCE268))
        GetCurrentThreadId();
    void* pContext = ((void*)sub_00000001412959D0());
    sub_00000001412958B0(pContext, pValue);
}

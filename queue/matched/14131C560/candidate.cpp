// 0x000000014131C560  passes a value to the current context's handler

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Object_14131BF80;
Object_14131BF80* sub_000000014131BF80();   // 0x000000014131BF80
void sub_000000014131BE60(void* pContext, void* pValue);   // 0x000000014131BE60

// 0x000000014131C560
void sub_000000014131C560(void* pValue)
{
    ((void*)sub_000000014131BF80());
    if ((*(void* volatile*)&g_0000000141EBD620))
        GetCurrentThreadId();
    void* pContext = ((void*)sub_000000014131BF80());
    sub_000000014131BE60(pContext, pValue);
}

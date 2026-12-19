// FOG_GetReturnAddress (Fog): the retail D2_ASSERT helper; returns its caller's return address (the call site of the
// failed assert), which FOG_DisplayHalt reports.
extern "C" void* _ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)

// 0x00000001407C0760
extern "C" const char* __cdecl FOG_GetReturnAddress()
{
    return (const char*)_ReturnAddress();
}

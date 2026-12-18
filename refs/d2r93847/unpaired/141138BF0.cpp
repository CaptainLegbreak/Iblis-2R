// True when the second argument's dynamic type derives from the class whose RTTI type descriptor is 0x142A1C060
// (source type descriptor 0x142A1C030). Non-original: stands for `dynamic_cast<Derived*>(pObject) != nullptr`,
// written as the runtime call the compiler makes because the classes' names (in their type descriptors) are not
// known yet.

extern "C" void* __cdecl __RTDynamicCast(void* pObject, long nVfDelta, void* pSourceType, void* pTargetType, int bIsReference);
extern unsigned char g_0000000142A1C030[];   // 0x0000000142A1C030
extern unsigned char g_0000000142A1C060[];   // 0x0000000142A1C060

// 0x0000000141138BF0
bool sub_0000000141138BF0(void* pUnused, void* pObject)
{
    return __RTDynamicCast(pObject, 0, g_0000000142A1C030, g_0000000142A1C060, 0) != nullptr;
}

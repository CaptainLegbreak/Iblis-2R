// Rethrows the stored exception; the runtime call does not return.
[[noreturn]] void __cdecl __ExceptionPtrRethrow(const void* pException);

// 0x0000000140BB5570
void sub_0000000140BB5570(const void* pException)
{
    __ExceptionPtrRethrow(pException);
}

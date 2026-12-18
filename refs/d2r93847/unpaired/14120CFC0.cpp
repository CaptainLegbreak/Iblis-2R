// Rethrows the exception the pointer refers to (the runtime's __ExceptionPtrRethrow, which does not return).

[[noreturn]] void __cdecl __ExceptionPtrRethrow(const void* pException);

// 0x000000014120CFC0
void sub_000000014120CFC0(const void* pException)
{
    __ExceptionPtrRethrow(pException);
}

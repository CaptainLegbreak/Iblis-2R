struct __acrt_ptd;
extern __acrt_ptd* __acrt_getptd(); // 0x0000000141507A14
extern void sub_0000000141507CBC(void*, char**); // 0x0000000141507CBC
// 0x00000001414FF2F4
void* localeconv()
{
    __acrt_ptd* ptd = __acrt_getptd();
    char* loc = *reinterpret_cast<char**>(reinterpret_cast<char*>(ptd) + 0x90);
    sub_0000000141507CBC(ptd, &loc);
    return *reinterpret_cast<void**>(loc + 0xf8);
}

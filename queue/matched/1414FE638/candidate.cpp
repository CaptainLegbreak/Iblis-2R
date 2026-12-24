struct __acrt_ptd;
extern __acrt_ptd* __acrt_getptd(); // 0x0000000141507A14
extern void sub_0000000141507CBC(void*, char**); // 0x0000000141507CBC
// 0x00000001414FE638
int ___lc_collate_cp_func()
{
    __acrt_ptd* ptd = __acrt_getptd();
    char* loc = *reinterpret_cast<char**>(reinterpret_cast<char*>(ptd) + 0x90);
    sub_0000000141507CBC(ptd, &loc);
    return *reinterpret_cast<int*>(loc + 0x14);
}

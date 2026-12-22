struct __acrt_ptd;
extern __acrt_ptd* __acrt_getptd(); // 0x00000001415960D4
extern void sub_000000014159637C(void*, char**); // 0x000000014159637C
// 0x000000014158CD5C
int ___mb_cur_max_func()
{
    __acrt_ptd* ptd = __acrt_getptd();
    char* loc = *reinterpret_cast<char**>(reinterpret_cast<char*>(ptd) + 0x90);
    sub_000000014159637C(ptd, &loc);
    return *reinterpret_cast<int*>(loc + 8);
}

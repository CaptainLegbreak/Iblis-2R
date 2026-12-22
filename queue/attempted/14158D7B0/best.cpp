// iblis: eh:sc
struct GuardCtx { void* a; void* b; };
void __acrt_eagerly_load_locale_apis();
int sub_000000014158D4D4(int*, int*, GuardCtx*, int*);   // 0x000000014158D4D4
// 0x000000014158D7B0
int setlocale(int category, const char* locale)
{
    __acrt_eagerly_load_locale_apis();
    GuardCtx ctx;
    ctx.a = &category;
    ctx.b = &locale;
    int lock1 = 4;
    int lock2 = 4;
    return sub_000000014158D4D4(&lock1, &lock2, &ctx, &lock2);
}

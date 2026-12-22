// iblis: eh:sc
struct GuardCtx { void* a; void* b; };
int sub_0000000141592BF0(int*, int*, GuardCtx*, int*);   // 0x0000000141592BF0
// 0x0000000141592FB4
int _register_onexit_function(void* table, void* func)
{
    GuardCtx ctx;
    ctx.a = &table;
    ctx.b = &func;
    int lock1 = 2;
    int lock2 = 2;
    return sub_0000000141592BF0(&lock1, &lock2, &ctx, &lock2);
}

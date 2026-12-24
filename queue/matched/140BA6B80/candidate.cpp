class __multiple_inheritance Target;
typedef void (Target::*Method)(void* a, void* b);
struct Bound { void* p0; Method pmf; void* p18; void* a; Target* target; };

// 0x0000000140BA6B80
void sub_0000000140BA6B80(Bound* b, void** arg)
{
    Method m = b->pmf;
    (b->target->*m)(b->a, *arg);
}

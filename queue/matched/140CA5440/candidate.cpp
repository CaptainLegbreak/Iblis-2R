// non-original: volatile callback view retains each observed callback snapshot before argument setup.
struct Comparator_140CA5440{bool(*volatile less)(void*,const void*,const void*);void*pad;void*context;};
// 0x0000000140CA5440
const void* sub_0000000140CA5440(const void*a,const void*b,const void*c,const Comparator_140CA5440&cmp){bool ab=cmp.less(cmp.context,a,b);auto context=cmp.context;auto fn=cmp.less;if(ab){if(fn(context,b,c))return b;if(cmp.less(cmp.context,a,c))return c;return a;}if(fn(context,a,c))return a;if(cmp.less(cmp.context,b,c))return c;return b;}

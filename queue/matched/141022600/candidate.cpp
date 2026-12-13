// Calls a function with nine stored arguments (each kept in its own 16-byte slot).
struct Arguments_0000000141022600
{
    void* p0;  char aPad0[8];
    void* p1;  char aPad1[8];
    void* p2;  char aPad2[8];
    void* p3;  char aPad3[8];
    int n4;    char aPad4[12];
    int n5;    char aPad5[12];
    int n6;    char aPad6[12];
    int n7;    char aPad7[12];
    void* p8;
};

typedef void (*Function_0000000141022600)(void*, void*, void*, void*, int, int, int, int, void*);

// 0x0000000141022600
void sub_0000000141022600(Arguments_0000000141022600* pArgs, void* pUnused, Function_0000000141022600 pfnCall)
{
    pfnCall(pArgs->p0, pArgs->p1, pArgs->p2, pArgs->p3, pArgs->n4, pArgs->n5, pArgs->n6, pArgs->n7, pArgs->p8);
}

// Variadic forwarder: passes its fixed arguments and the va_list to the object's sixth virtual function.

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

struct sub_00000001412943C0_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void* Virtual5(void* pArg1, void* pArg2, va_list args);

    void* Call(void* pArg1, void* pArg2, ...);
};

// 0x00000001412943C0
void* sub_00000001412943C0_Object::Call(void* pArg1, void* pArg2, ...)
{
    va_list args;
    va_start(args, pArg2);
    return Virtual5(pArg1, pArg2, args);
}

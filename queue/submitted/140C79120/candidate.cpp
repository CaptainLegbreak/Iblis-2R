class Handler
{
public:
    virtual void v00();
    virtual void Call(void* const& a, void* const& b, void* const& c);
};
struct Slot
{
    unsigned long long nValue;
    Handler* Get() { return (*(const unsigned char*)this & 1) ? (Handler*)(nValue & ~1ull) : (Handler*)this; }
};
struct Obj { char pad[0x128]; Slot handler; };

// 0x0000000140C79120
void sub_0000000140C79120(Obj* o, char* a, char* b, char* c)
{
    if (o->handler.Get())
        o->handler.Get()->Call(a, b, c);
}

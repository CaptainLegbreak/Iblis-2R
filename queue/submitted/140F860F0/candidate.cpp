class C { public: virtual void f(void* p); };
struct Obj { char pad[0x140]; C c; char pad2[0x10]; char d; };

// 0x0000000140F860F0
bool sub_0000000140F860F0(Obj* o)
{
    C* c = &o->c;
    c->f((char*)c + 0x18);
    return true;
}

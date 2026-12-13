class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Write(void* p, struct Range* r);
};
struct Range { const char* pBegin; const char* pEnd; };
struct D2Opaque140C796E0Strc;
extern D2Opaque140C796E0Strc g_0000000141A24A98;   // 0x0000000141A24A98

// 0x0000000140C79780
void sub_0000000140C79780(void* unused, void* p, const char* s, unsigned long long n)
{
    Range r;
    r.pBegin = s;
    r.pEnd = s + n;
    ((Iface*)&g_0000000141A24A98)->Write(p, &r);
}

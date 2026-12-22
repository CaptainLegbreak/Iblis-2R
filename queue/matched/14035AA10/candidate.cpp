#include <intrin.h>
#include <new>
struct D2UnitStrc_14035AA10
{
    char pad[8];
    int dwUnitId;
};
struct Target_14035EB80
{
    int nId;
};
struct StringRange_14035EB80
{
    const char *pBegin, *pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int, StringRange_14035EB80*);
};
extern char g_0000000141A04A30[];             // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push, 1)
struct Small
{
    unsigned char header, value;
    unsigned short id;
    int unit;
};
struct Medium
{
    unsigned char header;
    unsigned short id;
    int unit;
    unsigned short value;
};
struct Large
{
    unsigned char header;
    unsigned short id;
    int unit, value;
};
#pragma pack(pop)
template <class Packet>
inline void Send(Target_14035EB80* t, Packet& p)
{
    if (t)
    {
        sub_000000014035FA10(t);
        StringRange_14035EB80 r = {reinterpret_cast<const char*>(&p), reinterpret_cast<const char*>(&p) + sizeof(p)};
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(t->nId, &r);
    }
}
inline int Id(D2UnitStrc_14035AA10* u)
{
    return u ? u->dwUnitId : -1;
}
// 0x000000014035AA10
void sub_000000014035AA10(Target_14035EB80* t, D2UnitStrc_14035AA10* u, unsigned short id, int first, int last)
{ Target_14035EB80* k_t = t; // non-original: discarded frame-address intrinsic requests the observed frame-pointer convention.
    (void)_ReturnAddress();
    int& unitId = *(int*)&t; unitId = -1;
    unsigned diff = static_cast<unsigned>(last) - static_cast<unsigned>(first);
    if (diff < 255)
    {
        Small p;
        p.header = 0xa1;
        p.id = id;
        if (u)
            unitId = u->dwUnitId;
        p.unit = unitId;
        p.value = static_cast<unsigned char>(diff);
        Send(k_t, p);
    }
    else if (diff < 65535)
    {
        Medium p;
        p.id = id;
        p.header = 0xa2;
        if (u)
            unitId = u->dwUnitId;
        p.unit = unitId;
        p.value = static_cast<unsigned short>(diff);
        Send(k_t, p);
    }
    else
    {
        Large p;
        p.id = id;
        p.header = 0xa0;
        if (u)
            unitId = u->dwUnitId;
        p.unit = unitId;
        p.value = first;
        Send(k_t, p);
    }
}

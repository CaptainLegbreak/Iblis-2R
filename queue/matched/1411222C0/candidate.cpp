#include <string.h>
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Message_0000000141175800
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Value_1411222C0
{
    const void* pVtbl;                          // 0x00
    unsigned char aMetadata[8];                 // 0x08
    int n10;                                    // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C

    Value_1411222C0(const Value_1411222C0& tFrom)
    {
        pVtbl = g_00000001417CBD98;
        *(void**)aMetadata = 0;
        n14 = 0;
        n18 = 0;
        memset(&n10, 0, sizeof(n10));
        ((Message_0000000141175800*)this)->MergeFrom(*(const Message_0000000141175800*)&tFrom);
    }
    ~Value_1411222C0()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(aMetadata);
    }
};

struct Pair_1411222C0;
namespace Instance_141E0FE40
{
static Pair_1411222C0* default_instance_;   // 0x0000000141E0FE40
}
struct Pair_1411222C0
{
    char pad00[0x18];
    Value_1411222C0* pFirst;                    // 0x18
    Value_1411222C0* pSecond;                   // 0x20
    const Value_1411222C0& First() const { return pFirst ? *pFirst : *Instance_141E0FE40::default_instance_->pFirst; }
    const Value_1411222C0& Second() const { return pSecond ? *pSecond : *Instance_141E0FE40::default_instance_->pSecond; }
};
struct Update_1411222C0;
namespace Instance_141E0FE00
{
static Update_1411222C0* default_instance_;   // 0x0000000141E0FE00
}
struct Update_1411222C0
{
    char pad00[0x20];
    Pair_1411222C0* pPair;                      // 0x20
    const Pair_1411222C0& Pair() const { return pPair ? *pPair : *Instance_141E0FE00::default_instance_->pPair; }
};

struct Sink_141145CA0;
void sub_0000000141145CA0(Sink_141145CA0* pSink, Value_1411222C0* pValue, const Pair_1411222C0* pPair);   // 0x0000000141145CA0
struct Argument_1410EC550;
struct Event_1410EC550
{
    void Broadcast(Argument_1410EC550& tA);   // 0x00000001410EC550
};

struct Owner_1411222C0
{
    char pad000[0x40];
    int nSide;                                  // 0x40
    char pad044[0x190 - 0x44];
    Event_1410EC550 tEvent;                     // 0x190
    char pad191[0x230 - 0x191];
    Sink_141145CA0* pSink;                      // 0x230
    void Apply(const Update_1411222C0& tUpdate);
};

// 0x00000001411222C0
void Owner_1411222C0::Apply(const Update_1411222C0& tUpdate)
{
    Value_1411222C0 tValue(tUpdate.Pair().First().n18 == nSide ? tUpdate.Pair().Second() : tUpdate.Pair().First());
    sub_0000000141145CA0(pSink, &tValue, &tUpdate.Pair());
    tEvent.Broadcast((Argument_1410EC550&)tUpdate);
}

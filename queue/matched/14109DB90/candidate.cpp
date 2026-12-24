#include <string.h>
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Message_00000001410F1350
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Value_14109DB90
{
    const void* pVtbl;                          // 0x00
    unsigned char aMetadata[8];                 // 0x08
    int n10;                                    // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C

    Value_14109DB90(const Value_14109DB90& tFrom)
    {
        pVtbl = g_00000001416DE3E8;
        *(void**)aMetadata = 0;
        n14 = 0;
        n18 = 0;
        memset(&n10, 0, sizeof(n10));
        ((Message_00000001410F1350*)this)->MergeFrom(*(const Message_00000001410F1350*)&tFrom);
    }
    ~Value_14109DB90()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(aMetadata);
    }
};

struct Pair_14109DB90;
namespace Instance_141D20C18
{
static Pair_14109DB90* default_instance_;   // 0x0000000141D20C18
}
struct Pair_14109DB90
{
    char pad00[0x18];
    Value_14109DB90* pFirst;                    // 0x18
    Value_14109DB90* pSecond;                   // 0x20
    const Value_14109DB90& First() const { return pFirst ? *pFirst : *Instance_141D20C18::default_instance_->pFirst; }
    const Value_14109DB90& Second() const { return pSecond ? *pSecond : *Instance_141D20C18::default_instance_->pSecond; }
};
struct Update_14109DB90;
namespace Instance_141D20BF8
{
static Update_14109DB90* default_instance_;   // 0x0000000141D20BF8
}
struct Update_14109DB90
{
    char pad00[0x20];
    Pair_14109DB90* pPair;                      // 0x20
    const Pair_14109DB90& Pair() const { return pPair ? *pPair : *Instance_141D20BF8::default_instance_->pPair; }
};

struct Sink_1410C1660;
void sub_00000001410C1660(Sink_1410C1660* pSink, Value_14109DB90* pValue, const Pair_14109DB90* pPair);   // 0x00000001410C1660
struct Argument_141068270;
struct Event_141068270
{
    void Broadcast(Argument_141068270& tA);   // 0x0000000141068270
};

struct Owner_14109DB90
{
    char pad000[0x40];
    int nSide;                                  // 0x40
    char pad044[0x190 - 0x44];
    Event_141068270 tEvent;                     // 0x190
    char pad191[0x230 - 0x191];
    Sink_1410C1660* pSink;                      // 0x230
    void Apply(const Update_14109DB90& tUpdate);
};

// 0x000000014109DB90
void Owner_14109DB90::Apply(const Update_14109DB90& tUpdate)
{
    Value_14109DB90 tValue(tUpdate.Pair().First().n18 == nSide ? tUpdate.Pair().Second() : tUpdate.Pair().First());
    sub_00000001410C1660(pSink, &tValue, &tUpdate.Pair());
    tEvent.Broadcast((Argument_141068270&)tUpdate);
}

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141724420[];   // 0x0000000141724420

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_14139CDA0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14139CDA0()
    {

        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        nSize = 0;
        pData[0] = 0;

    }
};

struct Base_14139CDA0
{
    const void* pVtbl;

    Base_14139CDA0() { pVtbl = g_0000000141724420; }
};

struct Object_14139CDA0 : Base_14139CDA0
{
    String_14139CDA0 tName;                 // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    int n44;                                // 0x44
    ProtoString_14132B2C0* pFirst;          // 0x48
    ProtoString_14132B2C0* pSecond;         // 0x50

    // Inlined here (LTCG); the verified body of 0x000000014139CDA0.
    Object_14139CDA0()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        pFirst = pEmpty;
        nCachedSize = 0;
        pSecond = pEmpty;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Message_14139CE70;
void sub_000000014139CE70(Message_14139CE70* pMessage);   // 0x000000014139CE70

struct Sink_1412D0740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Send(Object_14139CDA0* pMessage);   // slot 2
};

// The source of the four values: two ints and a 64-bit id split into its high and low halves.
struct Source_1412D0740
{
    char gap0[0x38];
    int n38;                        // 0x38
    int n3C;                        // 0x3C
    char gap40[8];
    unsigned long long nId;         // 0x48
};

struct Owner_1412D0740
{
    char gap0[0x1A8];
    Sink_1412D0740* pSink;          // 0x1A8

    void sub_00000001412D0740(const Source_1412D0740* pSource);
};

// Builds a message with the source's two ints and the high and low halves of its id (all four marked set), sends it
// to this object's sink and destroys it.
// 0x00000001412D0740
void Owner_1412D0740::sub_00000001412D0740(const Source_1412D0740* pSource)
{
    Object_14139CDA0 tMessage;
    tMessage.aHasBits[0] |= 1;
    tMessage.n38 = pSource->n38;
    tMessage.aHasBits[0] |= 2;
    tMessage.n3C = pSource->n3C;
    tMessage.aHasBits[0] |= 4;
    tMessage.n40 = (int)(pSource->nId >> 32);
    tMessage.aHasBits[0] |= 8;
    tMessage.n44 = (int)pSource->nId;
    pSink->Send(&tMessage);
    sub_000000014139CE70(reinterpret_cast<Message_14139CE70*>(&tMessage));
}

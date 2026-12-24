extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_00000001418111D0[];   // 0x00000001418111D0

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_14142A770
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14142A770()
    {

        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        nSize = 0;
        pData[0] = 0;

    }
};

struct Base_14142A770
{
    const void* pVtbl;

    Base_14142A770() { pVtbl = g_00000001418111D0; }
};

struct Object_14142A770 : Base_14142A770
{
    String_14142A770 tName;                 // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    int n44;                                // 0x44
    ProtoString_1413B9650* pFirst;          // 0x48
    ProtoString_1413B9650* pSecond;         // 0x50

    // Inlined here (LTCG); the verified body of 0x000000014142A770.
    Object_14142A770()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

struct Message_14142A840;
void sub_000000014142A840(Message_14142A840* pMessage);   // 0x000000014142A840

struct Sink_141351CB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Send(Object_14142A770* pMessage);   // slot 2
};

// The source of the four values: two ints and a 64-bit id split into its high and low halves.
struct Source_141351CB0
{
    char gap0[0x38];
    int n38;                        // 0x38
    int n3C;                        // 0x3C
    char gap40[8];
    unsigned long long nId;         // 0x48
};

struct Owner_141351CB0
{
    char gap0[0x1A8];
    Sink_141351CB0* pSink;          // 0x1A8

    void sub_0000000141351CB0(const Source_141351CB0* pSource);
};

// Builds a message with the source's two ints and the high and low halves of its id (all four marked set), sends it
// to this object's sink and destroys it.
// 0x0000000141351CB0
void Owner_141351CB0::sub_0000000141351CB0(const Source_141351CB0* pSource)
{
    Object_14142A770 tMessage;
    tMessage.aHasBits[0] |= 1;
    tMessage.n38 = pSource->n38;
    tMessage.aHasBits[0] |= 2;
    tMessage.n3C = pSource->n3C;
    tMessage.aHasBits[0] |= 4;
    tMessage.n40 = (int)(pSource->nId >> 32);
    tMessage.aHasBits[0] |= 8;
    tMessage.n44 = (int)pSource->nId;
    pSink->Send(&tMessage);
    sub_000000014142A840(reinterpret_cast<Message_14142A840*>(&tMessage));
}

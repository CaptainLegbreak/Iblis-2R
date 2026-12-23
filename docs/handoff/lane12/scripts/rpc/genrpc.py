import sys,os,re; sys.path.insert(0,'/root'); from sd import *
CORE='''#include "D2R/Allocator.h"
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nCount);
#pragma intrinsic(memcmp)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A blz string: the buffer is owned when nCapacity is not negative.
struct String_V
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_V()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Fll;
        aBuffer[0] = 0;
    }
    __forceinline ~String_V()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    int Compare(const String_V& tOther) const
    {
        const unsigned long long nCount = tOther.nSize < nSize ? tOther.nSize : nSize;
        if (nCount)
        {
            const int nResult = memcmp(pData, tOther.pData, nCount);
            if (nResult)
                return nResult;
        }
        return (int)nSize - (int)tOther.nSize;
    }
};

// What a call ended with: an error code and a message.
struct RpcResult_V
{
    unsigned int nCode;                     // 0x00
    String_V sMessage;                      // 0x08

    __forceinline explicit RpcResult_V(unsigned int nError) : nCode(nError) {}
};

struct IPayload_V
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_V& tResult);
};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

    IPayload_V* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_V*)(nValue & ~1ull) : (IPayload_V*)this; }
    void operator()(const RpcResult_V& tResult) const { Get()->Invoke(tResult); }
};

extern void* g_HANDLER[];   // 0xHANDLER
// iblis: differs it is a virtual function table, an array of function pointers
// Waits for the response and hands it to the caller's callback.
struct ResponseHandler_V
{
    void** pVtbl;                           // 0x00
    Payload_1413832F0 tCallback;            // 0x08

    __forceinline ResponseHandler_V(const Payload_1413832F0& tOther) : pVtbl(g_HANDLER), tCallback(tOther) {}
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct ResponseQueue_V;
unsigned int sub_000000014114D710(ResponseQueue_V* pThis, ResponseHandler_V* pHandler);   // 0x000000014114D710

struct IConnection_V
{
    virtual ResponseQueue_V* GetResponses();
    virtual bool IsReady();
};
struct IMessage_V;

extern void* g_00000001417EA208[];   // 0x00000001417EA208
// iblis: differs it is a virtual function table, an array of function pointers
struct Message_14126D680;
void sub_000000014126D680(Message_14126D680* pThis);   // 0x000000014126D680
struct RepeatedField_V
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_V() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
};
// The header sent ahead of a request (a generated protobuf message).
struct Message_14126D680
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char unk0x18[0x10];
    unsigned int nToken;                    // 0x28
    char unk0x2C[4];
    RepeatedField_V tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_V tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_V tField78;               // 0x78
    RepeatedField_V tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_14126D680() : pVtbl(g_00000001417EA208), pMetadata(nullptr) { sub_000000014126D680(this); }
    ~Message_14126D680();   // 0x000000014126D6F0
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_0000000141164D00(Message_14126D680* pThis, const String_V& sValue);   // 0x0000000141164D00

struct IRpcClient_V
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_V* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_14126D680* pHeader, const IMessage_V* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_V* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
'''
STR='''extern String_V g_0000000141EBC938;   // 0x0000000141EBC938
// iblis: differs the static-object constructors see it as bytes
extern String_V g_0000000141EBC6B0;   // 0x0000000141EBC6B0
// iblis: differs the static-object constructors see it as bytes
'''
VIEW='''// A string's characters without its buffer.
struct StringView_V
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_V(const String_V& sOther) : pData(sOther.pData), nSize(sOther.nSize) {}
};
__forceinline int Compare_V(const StringView_V& sLeft, const String_V& sRight)
{
    const unsigned long long nCount = sRight.nSize < sLeft.nSize ? sRight.nSize : sLeft.nSize;
    if (nCount)
    {
        const int nResult = memcmp(sLeft.pData, sRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)sLeft.nSize - (int)sRight.nSize;
}

'''
def info(v):
    L=dis(v); va=int(v,16); d={}
    ad={}
    for i,(a,t) in enumerate(L[:-1]):
        m=re.search(r'rip ([+-]) 0x([0-9a-f]+)',t)
        if m: ad[a]=L[i+1][0]+va+(1 if m[1]=='+' else -1)*int(m[2],16)
    d['refs']=ad; d['L']=L
    k=[i for i,(a,t) in enumerate(L) if t=='mov edx, 0x30'][0]
    d['handler']=[ad[a] for a,t in L[k:k+12] if t.startswith('lea rax, [rip')][0]
    k=[i for i,(a,t) in enumerate(L) if t=='call 0x141164d00'][0]
    d['target']=[ad.get(a) for a,t in L[k-3:k] if 'rdx' in t.split(',')[0]][0]
    k=[i for i,(a,t) in enumerate(L) if t=='call qword ptr [rax + 0x18]'][-1]
    for a,t in L[k-10:k]:
        m=re.match(r'mov edx, (0x[0-9a-f]+|\d+)',t)
        if m: d['service']=int(m[1],0)
        m=re.match(r'mov r8d, (0x[0-9a-f]+|\d+)',t)
        if m: d['method']=int(m[1],0)
    return d
def make(v,kind=None):
    d=info(v); size=F[va_key(v)]['size']
    kind=kind or {792:'default',788:'param'}[size]
    if kind=='default': arg=''; s='g_0000000141EBC938'
    else: arg='const String_V& sTarget, '; s='sTarget'
    src=CORE+STR+'''
// Calls method %d of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x0000000V
void sub_0000000V(unsigned int nConnection, %sconst IMessage_V* pRequest, const Payload_1413832F0& tCallback)
{
    IConnection_V* pConnection = g_0000000141EBC5B8.pSink->GetConnection(nConnection);
    if (!pConnection)
    {
        tCallback(RpcResult_V(0xBD3));
        return;
    }
    ResponseQueue_V* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_V(0x76C));
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_V(0xBCD));
        return;
    }
    unsigned int nToken = sub_000000014114D710(pResponses, new ResponseHandler_V(tCallback));
    Message_14126D680 tHeader;
    tHeader.SetToken(nToken);
    if (%s.Compare(g_0000000141EBC6B0) != 0)
        sub_0000000141164D00(&tHeader, %s);
    g_0000000141EBC5B8.pSink->Send(0x%X, %d, nConnection, &tHeader, pRequest);
}
'''%(d['method'],arg,s,s,d['service'],d['method'])
    if kind=='param':
        src=src.replace(STR,STR[STR.index('extern String_V g_0000000141EBC6B0'):])
        a=src.index('    int Compare(const String_V& tOther) const'); b=src.index('};\n',a); src=src[:a]+src[b:]
        src=src.replace('// What a call ended with',VIEW+'// What a call ended with').replace('sTarget.Compare(g_0000000141EBC6B0)','Compare_V(sTarget, g_0000000141EBC6B0)')
    if d['target']: src=src.replace('0000000141EBC938','%016X'%d['target'])
    return src.replace('HANDLER','%016X'%d['handler']).replace('_V','_'+v).replace('0000000V','0000000'+v)
if __name__=='__main__':
    for v in sys.argv[1:]:
        p='/home/claude/iblis-2r/work/'+v; os.makedirs(p,exist_ok=True); open(p+'/candidate.cpp','w').write(make(v)); 

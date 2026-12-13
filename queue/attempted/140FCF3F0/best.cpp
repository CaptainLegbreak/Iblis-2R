// Queues a request of kind 0x21 for the key, handled by the given member function.

struct HandlerBaseA_140FCF3F0 { void* pA; };
struct HandlerBaseB_140FCF3F0 { void* pB; };

class Handler_140FCF3F0 : public HandlerBaseA_140FCF3F0, public HandlerBaseB_140FCF3F0
{
public:
    void OnRequest(void* pArg);   // 0x0000000140FCAB70
};
typedef void (Handler_140FCF3F0::*Method_140FCF3F0)(void* pArg);

struct Key_140FCF3F0
{
    unsigned long long nId;
    int nA;
    int nB;
};

struct Request_140FCF3F0
{
    Key_140FCF3F0 tKey;
    int nKind;
};

void sub_0000000140FC9A00(void* pQueue, void* pTarget, Request_140FCF3F0 tRequest, Method_140FCF3F0 pfnMethod);   // 0x0000000140FC9A00

// 0x0000000140FCF3F0
void sub_0000000140FCF3F0(const Key_140FCF3F0* pKey, void* pQueue, void* pTarget)
{
    Request_140FCF3F0 tRequest;
    tRequest.tKey = *pKey;
    tRequest.nKind = 0x21;
    sub_0000000140FC9A00(pQueue, pTarget, tRequest, &Handler_140FCF3F0::OnRequest);
}

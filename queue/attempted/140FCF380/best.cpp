// Queues a request of kind 0x21 for the key, handled by the given member function.

struct HandlerBaseA_140FCF380 { void* pA; };
struct HandlerBaseB_140FCF380 { void* pB; };

class Handler_140FCF380 : public HandlerBaseA_140FCF380, public HandlerBaseB_140FCF380
{
public:
    void OnRequest(void* pArg);   // 0x0000000140FCAA20
};
typedef void (Handler_140FCF380::*Method_140FCF380)(void* pArg);

struct Key_140FCF380
{
    unsigned long long nId;
    int nA;
    int nB;
};

struct Request_140FCF380
{
    Key_140FCF380 tKey;
    int nKind;
};

void sub_0000000140FC9A00(void* pQueue, void* pTarget, Request_140FCF380 tRequest, Method_140FCF380 pfnMethod);   // 0x0000000140FC9A00

// 0x0000000140FCF380
void sub_0000000140FCF380(const Key_140FCF380* pKey, void* pQueue, void* pTarget)
{
    Request_140FCF380 tRequest;
    tRequest.tKey = *pKey;
    tRequest.nKind = 0x21;
    sub_0000000140FC9A00(pQueue, pTarget, tRequest, &Handler_140FCF380::OnRequest);
}

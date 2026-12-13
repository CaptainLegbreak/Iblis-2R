// Queues a request of kind 0x21 for the key, handled by the given member function.

struct HandlerBaseA_140FCF460 { void* pA; };
struct HandlerBaseB_140FCF460 { void* pB; };

class Handler_140FCF460 : public HandlerBaseA_140FCF460, public HandlerBaseB_140FCF460
{
public:
    void OnRequest(void* pArg);   // 0x0000000140FCACC0
};
typedef void (Handler_140FCF460::*Method_140FCF460)(void* pArg);

struct Key_140FCF460
{
    unsigned long long nId;
    int nA;
    int nB;
};

struct Request_140FCF460
{
    Key_140FCF460 tKey;
    int nKind;
};

void sub_0000000140FC9A00(void* pQueue, void* pTarget, Request_140FCF460 tRequest, Method_140FCF460 pfnMethod);   // 0x0000000140FC9A00

// 0x0000000140FCF460
void sub_0000000140FCF460(const Key_140FCF460* pKey, void* pQueue, void* pTarget)
{
    Request_140FCF460 tRequest;
    tRequest.tKey = *pKey;
    tRequest.nKind = 0x21;
    sub_0000000140FC9A00(pQueue, pTarget, tRequest, &Handler_140FCF460::OnRequest);
}

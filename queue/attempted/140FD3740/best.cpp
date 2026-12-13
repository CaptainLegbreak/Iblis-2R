// Queues a request of kind 0x21 for the key, handled by the given member function.

struct HandlerBaseA_140FD3740 { void* pA; };
struct HandlerBaseB_140FD3740 { void* pB; };

class Handler_140FD3740 : public HandlerBaseA_140FD3740, public HandlerBaseB_140FD3740
{
public:
    void OnRequest(void* pArg);   // 0x0000000140FCAE10
};
typedef void (Handler_140FD3740::*Method_140FD3740)(void* pArg);

struct Key_140FD3740
{
    unsigned long long nId;
    int nA;
    int nB;
};

struct Request_140FD3740
{
    Key_140FD3740 tKey;
    int nKind;
};

void sub_0000000140FC9CC0(void* pQueue, int nFlags, Request_140FD3740 tRequest, Method_140FD3740 pfnMethod, int nPriority);   // 0x0000000140FC9CC0

// 0x0000000140FD3740
void sub_0000000140FD3740(const Key_140FD3740* pKey, void* pQueue)
{
    Request_140FD3740 tRequest;
    tRequest.tKey = *pKey;
    tRequest.nKind = 0x21;
    sub_0000000140FC9CC0(pQueue, 0, tRequest, &Handler_140FD3740::OnRequest, 0);
}

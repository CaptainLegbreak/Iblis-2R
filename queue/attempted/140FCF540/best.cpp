// Queues a request of kind 0x21 for the key, handled by the given member function.

struct HandlerBaseA_140FCF540 { void* pA; };
struct HandlerBaseB_140FCF540 { void* pB; };

class Handler_140FCF540 : public HandlerBaseA_140FCF540, public HandlerBaseB_140FCF540
{
public:
    void OnRequest(void* pArg);   // 0x0000000140FCAA20
};
typedef void (Handler_140FCF540::*Method_140FCF540)(void* pArg);

struct Key_140FCF540
{
    unsigned long long nId;
    int nA;
    int nB;
};

struct Request_140FCF540
{
    Key_140FCF540 tKey;
    int nKind;
};

void sub_0000000140FC9A00(void* pQueue, int nFlags, Request_140FCF540 tRequest, Method_140FCF540 pfnMethod);   // 0x0000000140FC9A00

// 0x0000000140FCF540
void sub_0000000140FCF540(const Key_140FCF540* pKey, void* pQueue)
{
    Request_140FCF540 tRequest;
    tRequest.tKey = *pKey;
    tRequest.nKind = 0x21;
    sub_0000000140FC9A00(pQueue, 0, tRequest, &Handler_140FCF540::OnRequest);
}

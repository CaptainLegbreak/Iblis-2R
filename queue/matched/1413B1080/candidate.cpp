// mDNSResponder's dnssd_clientstub.c: FreeDNSServiceOp.
#define NULL 0
typedef unsigned long long dnssd_sock_t;
#define dnssd_InvalidSocket ((dnssd_sock_t)-1)
#define ValidatorBits 0x12345678

void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime's free, called here with the block as C code calls it
#define free sub_000000014157AA04

void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
#define syslog(priority, ...) sub_00000001413B0D60((void*)(priority), __VA_ARGS__)
#define LOG_WARNING 0x1388

typedef struct _DNSRecordRef_t DNSRecord;
struct _DNSRecordRef_t
{
    DNSRecord* recnext;                     // 0x00
};

typedef struct _DNSServiceOp_t DNSServiceOp;
struct _DNSServiceOp_t
{
    DNSServiceOp* next;                     // 0x00
    DNSServiceOp* primary;                  // 0x08
    dnssd_sock_t sockfd;                    // 0x10
    dnssd_sock_t validator;                 // 0x18
    unsigned long long uid;                 // 0x20
    unsigned int op;                        // 0x28
    unsigned int max_index;                 // 0x2C
    unsigned int logcounter;                // 0x30
    int* moreptr;                           // 0x38
    void* ProcessReply;                     // 0x40
    void* AppCallback;                      // 0x48
    void* AppContext;                       // 0x50
    DNSRecord* rec;                         // 0x58
    void* kacontext;                        // 0x60
};

// 0x00000001413B1080
void FreeDNSServiceOp(DNSServiceOp* x)
{
    // We don't use our DNSServiceRefValid macro here because if we're cleaning up after a socket() call failed
    // then sockfd could legitimately contain a failing value (e.g. dnssd_InvalidSocket)
    if ((x->sockfd ^ x->validator) != ValidatorBits)
        syslog(LOG_WARNING, "dnssd_clientstub attempt to dispose invalid DNSServiceRef %p %08X %08X", x, x->sockfd, x->validator);
    else
    {
        DNSRecord* rec = x->rec;
        x->next         = NULL;
        x->primary      = NULL;
        x->sockfd       = dnssd_InvalidSocket;
        x->validator    = 0xDDDDDDDD;
        x->op           = 0;
        x->max_index    = 0;
        x->logcounter   = 0;
        x->moreptr      = NULL;
        x->ProcessReply = NULL;
        x->AppCallback  = NULL;
        x->AppContext   = NULL;
        while (rec)
        {
            DNSRecord* next = rec->recnext;
            free(rec);
            rec = next;
        }
        if (x->kacontext)
        {
            free(x->kacontext);
            x->kacontext = NULL;
        }
        free(x);
    }
}

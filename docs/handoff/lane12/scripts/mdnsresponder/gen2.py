SA='''struct sockaddr_in
{
    unsigned short sin_family;              // 0x00
    unsigned short sin_port;                // 0x02
    unsigned long sin_addr;                 // 0x04
    char sin_zero[8];                       // 0x08
};
struct sockaddr;
extern "C" __declspec(dllimport) dnssd_sock_t __stdcall socket(int af, int type, int protocol);
extern "C" __declspec(dllimport) unsigned long __stdcall inet_addr(const char* cp);
'''
F['1413B1610']=('sends a request to the daemon and waits for its error code.',LOG+OP+HDR+CONV+FREE+WR+RD+WSA+SOCK+SA+'''extern "C" __declspec(dllimport) int __stdcall bind(dnssd_sock_t s, const sockaddr* name, int namelen);
extern "C" __declspec(dllimport) int __stdcall getsockname(dnssd_sock_t s, sockaddr* name, int* namelen);
extern "C" __declspec(dllimport) int __stdcall listen(dnssd_sock_t s, int backlog);
extern "C" __declspec(dllimport) dnssd_sock_t __stdcall accept(dnssd_sock_t s, sockaddr* addr, int* addrlen);
extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long netlong);
int sub_00000001413B0FD0(dnssd_sock_t sock);   // 0x00000001413B0FD0
#define set_waitlimit sub_00000001413B0FD0

#define deliver_request_bailout(MSG) \\
    do { syslog(LOG_WARNING, "dnssd_clientstub deliver_request: %s failed %d (%s)", (MSG), dnssd_errno, dnssd_strerror(dnssd_errno)); goto cleanup; } while(0)

// 0x00000001413B1610
int deliver_request(ipc_msg_hdr* hdr, DNSServiceOp* sdr)
{
    unsigned int datalen = hdr->datalen;    // We take a copy here because we're going to convert hdr->datalen to network byte order
    char* const data = (char*)hdr + sizeof(ipc_msg_hdr);
    dnssd_sock_t listenfd = dnssd_InvalidSocket, errsd = dnssd_InvalidSocket;
    int err = -65537;
    int MakeSeparateReturnSocket = 0;

    // Note: need to check hdr->op, not sdr->op.
    if (sdr->primary || hdr->op == 2 || hdr->op == 3 || hdr->op == 10 || hdr->op == 11)
        MakeSeparateReturnSocket = 1;

    if (!DNSServiceRefValid(sdr))
    {
        syslog(LOG_WARNING, "dnssd_clientstub deliver_request: invalid DNSServiceRef %p %08X %08X", sdr, sdr->sockfd, sdr->validator);
        return -65541;
    }

    if (MakeSeparateReturnSocket)
    {
        union { unsigned short s; unsigned char b[2]; } port;
        sockaddr_in caddr;
        int len = sizeof(caddr);
        listenfd = socket(2, 1, 0);
        if (listenfd == dnssd_InvalidSocket) deliver_request_bailout("TCP socket");

        caddr.sin_family = 2;
        caddr.sin_port   = 0;
        caddr.sin_addr   = inet_addr("127.0.0.1");
        if (bind(listenfd, (sockaddr*)&caddr, sizeof(caddr)) < 0) deliver_request_bailout("TCP bind");
        if (getsockname(listenfd, (sockaddr*)&caddr, &len)   < 0) deliver_request_bailout("TCP getsockname");
        if (listen(listenfd, 1)                              < 0) deliver_request_bailout("TCP listen");
        port.s = caddr.sin_port;
        data[0] = port.b[0];  // don't switch the byte order, as the
        data[1] = port.b[1];  // daemon expects it in network byte order
    }

    ConvertHeaderBytes(hdr);
    if (write_all(sdr->sockfd, (char*)hdr, datalen + sizeof(ipc_msg_hdr)) < 0)
    {
        syslog(0x3e8, "dnssd_clientstub deliver_request ERROR: write_all(%d, %lu bytes) failed", sdr->sockfd, (unsigned long)(datalen + sizeof(ipc_msg_hdr)));
        goto cleanup;
    }

    if (!MakeSeparateReturnSocket) errsd = sdr->sockfd;
    if (MakeSeparateReturnSocket || sdr->op == 16)
    {
        // At this point we may block in accept for a few milliseconds waiting for the daemon to connect back to us
        sockaddr_in daddr;
        int len = sizeof(daddr);
        if ((err = set_waitlimit(listenfd)) != 0) goto cleanup;
        errsd = accept(listenfd, (sockaddr*)&daddr, &len);
        if (errsd == dnssd_InvalidSocket) deliver_request_bailout("accept");
        closesocket(listenfd);
        listenfd = dnssd_InvalidSocket;
        if (sdr->op == 16)
        {
            err = 0;
            goto cleanup;
        }
    }

    // At this point we may block in read_all for a few milliseconds waiting for the daemon to send us the error code
    if ((err = set_waitlimit(errsd)) == 0)
    {
        if (read_all(errsd, (char*)&err, (int)sizeof(err)) < 0) err = -65563;
        else err = ntohl(err);
    }

cleanup:
    if (MakeSeparateReturnSocket)
    {
        if (listenfd != dnssd_InvalidSocket) closesocket(listenfd);
        if (errsd != dnssd_InvalidSocket) closesocket(errsd);
    }

    free(hdr);
    return err;
}
''')
F['1413B19B0']=('reads one or more replies from the daemon and passes them to their handler.',LOG+OP+HDR+(CBH%'ipc_msg_hdr ipc_hdr;    ')+CONV+MEM+FREE+RD+GU32+'''extern "C" void* __cdecl calloc(size_t nCount, size_t nSize);   // 0x00000001415885BC
// iblis: differs the runtime's calloc, declared as its header does
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

#define FD_SETSIZE 64
struct fd_set
{
    unsigned int fd_count;                  // 0x00
    dnssd_sock_t fd_array[FD_SETSIZE];      // 0x08
};
struct timeval { long tv_sec; long tv_usec; };
extern "C" __declspec(dllimport) int __stdcall select(int nfds, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, const timeval* timeout);
#define FD_ZERO(set) (((fd_set*)(set))->fd_count = 0)
#define FD_SET(fd, set) do { \\
    unsigned int __i; \\
    for (__i = 0; __i < ((fd_set*)(set))->fd_count; __i++) { \\
        if (((fd_set*)(set))->fd_array[__i] == (fd)) { \\
            break; \\
        } \\
    } \\
    if (__i == ((fd_set*)(set))->fd_count) { \\
        if (((fd_set*)(set))->fd_count < FD_SETSIZE) { \\
            ((fd_set*)(set))->fd_array[__i] = (fd); \\
            ((fd_set*)(set))->fd_count++; \\
        } \\
    } \\
} while(0)

// Says whether another message waits on the connection.
static __forceinline int more_bytes(dnssd_sock_t sd)
{
    timeval tv = { 0, 0 };
    fd_set readfds;
    fd_set* fs;
    int ret;

    if (sd < FD_SETSIZE)
    {
        fs = &readfds;
        FD_ZERO(fs);
    }
    else
    {
        // Compute the number of integers needed for storing "sd".
        int nfdbits = sizeof(int) * 8;
        int nints = (int)(sd / nfdbits) + 1;
        fs = (fd_set*)calloc(nints, (size_t)sizeof(int));
        if (fs == 0)
        {
            syslog(LOG_WARNING, "dnssd_clientstub more_bytes: malloc failed");
            return 0;
        }
    }
    FD_SET(sd, fs);
    ret = select((int)sd + 1, fs, 0, 0, &tv);
    if (fs != &readfds)
        free(fs);
    return (ret > 0);
}

extern int g_0000000141F67FF0;   // 0x0000000141F67FF0
#define num_logs g_0000000141F67FF0

// 0x00000001413B19B0
int DNSServiceProcessResult(DNSServiceOp* sdRef)
{
    int morebytes = 0;

    if (!sdRef)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult called with NULL DNSServiceRef");
        return -65540;
    }

    if (!DNSServiceRefValid(sdRef))
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult called with invalid DNSServiceRef %p %08X %08X", sdRef, sdRef->sockfd, sdRef->validator);
        return -65541;
    }

    if (sdRef->primary)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult undefined for kDNSServiceFlagsShareConnection subordinate DNSServiceRef %p", sdRef);
        return -65541;
    }

    if (!sdRef->ProcessReply)
    {
        if (num_logs < 10) syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult called with DNSServiceRef with no ProcessReply function");
        if (num_logs < 1000) num_logs++;
        else Sleep(1000);
        return -65541;
    }

    do
    {
        CallbackHeader cbh;
        char* data;

        // return NoError on EWOULDBLOCK. This will handle the case
        // where a non-blocking socket is told there is data, but it was a false positive.
        int result = read_all(sdRef->sockfd, (char*)&cbh.ipc_hdr, sizeof(cbh.ipc_hdr));
        if (result == -1)
        {
            // Set the ProcessReply to NULL before callback as the sdRef can get deallocated in the callback.
            sdRef->ProcessReply = 0;
            return -65563;
        }
        else if (result == -2)
        {
            if (morebytes && sdRef->logcounter < 100)
            {
                sdRef->logcounter++;
                syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult error: select indicated data was waiting but read_all returned EWOULDBLOCK");
            }
            return 0;
        }

        ConvertHeaderBytes(&cbh.ipc_hdr);
        if (cbh.ipc_hdr.version != VERSION)
        {
            syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult daemon version %d does not match client version %d", cbh.ipc_hdr.version, VERSION);
            sdRef->ProcessReply = 0;
            return -65551;
        }

        data = (char*)malloc(cbh.ipc_hdr.datalen);
        if (!data) return -65539;
        if (read_all(sdRef->sockfd, data, cbh.ipc_hdr.datalen) < 0)
        {
            sdRef->ProcessReply = 0;
            free(data);
            return -65563;
        }
        else
        {
            const char* ptr = data;
            cbh.cb_flags     = get_uint32(&ptr, data + cbh.ipc_hdr.datalen);
            cbh.cb_interface = get_uint32(&ptr, data + cbh.ipc_hdr.datalen);
            cbh.cb_err       = get_uint32(&ptr, data + cbh.ipc_hdr.datalen);

            // CAUTION: We have to handle the case where the client calls DNSServiceRefDeallocate from within the callback function.
            // To do this we set moreptr to point to morebytes. If the client does call DNSServiceRefDeallocate(),
            // then that routine will clear morebytes for us, and cause us to exit our loop.
            morebytes = more_bytes(sdRef->sockfd);
            if (morebytes)
            {
                cbh.cb_flags |= 1;
                sdRef->moreptr = &morebytes;
            }
            if (ptr) sdRef->ProcessReply(sdRef, &cbh, ptr, data + cbh.ipc_hdr.datalen);
            // Careful code here:
            // If morebytes is non-zero, that means we set sdRef->moreptr above, and the operation was not
            // cancelled out from under us, so now we need to clear sdRef->moreptr so we don't leave a stray
            // dangling pointer pointing to a long-gone stack location.
            if (morebytes) sdRef->moreptr = 0;
            free(data);
        }
    } while (morebytes);

    return 0;
}
''')
F['1413B1140']=('opens the connection to the daemon, or joins an operation to a shared one.',LOG+OP+MEM+FREE+FDO+WSA+SOCK+SA+'''extern "C" int __cdecl strcmp(const char* a, const char* b);   // 0x00000001415A95C0
extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short hostshort);
extern "C" __declspec(dllimport) int __stdcall connect(dnssd_sock_t s, const sockaddr* name, int namelen);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
struct WSADATA { char aData[408]; };
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short wVersionRequired, WSADATA* lpWSAData);
struct SC_HANDLE__;
typedef SC_HANDLE__* SC_HANDLE;
struct SERVICE_STATUS
{
    unsigned long dwServiceType;            // 0x00
    unsigned long dwCurrentState;           // 0x04
    unsigned long dwControlsAccepted;       // 0x08
    unsigned long dwWin32ExitCode;          // 0x0C
    unsigned long dwServiceSpecificExitCode;   // 0x10
    unsigned long dwCheckPoint;             // 0x14
    unsigned long dwWaitHint;               // 0x18
};
struct ENUM_SERVICE_STATUSA
{
    char* lpServiceName;                    // 0x00
    char* lpDisplayName;                    // 0x08
    SERVICE_STATUS ServiceStatus;           // 0x10
};
extern "C" __declspec(dllimport) SC_HANDLE __stdcall OpenSCManagerA(const char* lpMachineName, const char* lpDatabaseName, unsigned long dwDesiredAccess);
extern "C" __declspec(dllimport) int __stdcall EnumServicesStatusA(SC_HANDLE hSCManager, unsigned long dwServiceType, unsigned long dwServiceState,
    ENUM_SERVICE_STATUSA* lpServices, unsigned long cbBufSize, unsigned long* pcbBytesNeeded, unsigned long* lpServicesReturned, unsigned long* lpResumeHandle);
extern "C" __declspec(dllimport) int __stdcall CloseServiceHandle(SC_HANDLE hSCObject);

#define translate_errno(TEST, ERRNO, ALTERNATE) (TEST) ? 0 : (ERRNO) ? (ERRNO) : (ALTERNATE)

// Says whether the Bonjour service is there but stopped or paused.
static __forceinline int IsSystemServiceDisabled()
{
    ENUM_SERVICE_STATUSA* lpService = 0;
    SC_HANDLE sc;
    int ret = 0;
    unsigned long bytesNeeded = 0;
    unsigned long srvCount;
    unsigned long resumeHandle = 0;
    unsigned long dwBytes = 0;
    unsigned long i;
    int ok;
    long err;

    sc = OpenSCManagerA(0, 0, 4);
    err = translate_errno(sc, GetLastError(), -1);
    if (err) goto exit;

    for (;;)
    {
        ok = EnumServicesStatusA(sc, 0x30, 3, lpService, dwBytes, &bytesNeeded, &srvCount, &resumeHandle);
        if (ok || GetLastError() != 234) break;

        // Now we have enough information to allocate the memory
        if (lpService) free(lpService);
        dwBytes = bytesNeeded;
        lpService = (ENUM_SERVICE_STATUSA*)malloc(dwBytes);
        if (!lpService) goto exit;
    }

    err = translate_errno(ok, GetLastError(), -1);
    if (err) goto exit;

    for (i = 0; i < srvCount; i++)
    {
        if (strcmp(lpService[i].lpServiceName, "Bonjour Service") == 0)
        {
            if ((lpService[i].ServiceStatus.dwCurrentState == 7) || (lpService[i].ServiceStatus.dwCurrentState == 1)) ret = 1;
            break;
        }
    }

exit:
    if (lpService) free(lpService);
    if (sc) CloseServiceHandle(sc);
    return ret;
}

extern int g_0000000141F67FEC;   // 0x0000000141F67FEC
#define g_initWinsock g_0000000141F67FEC

// 0x00000001413B1140
int ConnectToServer(DNSServiceOp** ref, unsigned int flags, unsigned int op, ProcessReplyFn ProcessReply, void* AppCallback, void* AppContext)
{
    int NumTries = 0;
    sockaddr_in saddr;
    DNSServiceOp* sdr;

    if (!ref)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSService operation with NULL DNSServiceRef");
        return -65540;
    }

    if (flags & 0x4000)
    {
        if (!*ref)
        {
            syslog(LOG_WARNING, "dnssd_clientstub kDNSServiceFlagsShareConnection used with NULL DNSServiceRef");
            return -65540;
        }
        if (!DNSServiceRefValid(*ref) || (*ref)->op != 1 || (*ref)->primary)
        {
            syslog(LOG_WARNING, "dnssd_clientstub kDNSServiceFlagsShareConnection used with invalid DNSServiceRef %p %08X %08X", (*ref), (*ref)->sockfd, (*ref)->validator);
            *ref = 0;
            return -65541;
        }
    }

    if (!g_initWinsock)
    {
        WSADATA wsaData;
        g_initWinsock = 1;
        if (WSAStartup(0x0202, &wsaData) != 0)
        {
            *ref = 0;
            return -65563;
        }
    }
    // If the system service is disabled, we only want to try to connect once
    if (IsSystemServiceDisabled())
        NumTries = 4;

    sdr = (DNSServiceOp*)malloc(sizeof(DNSServiceOp));
    if (!sdr)
    {
        syslog(LOG_WARNING, "dnssd_clientstub ConnectToServer: malloc failed");
        *ref = 0;
        return -65539;
    }
    sdr->next          = 0;
    sdr->primary       = 0;
    sdr->sockfd        = dnssd_InvalidSocket;
    sdr->validator     = sdr->sockfd ^ ValidatorBits;
    sdr->op            = op;
    sdr->max_index     = 0;
    sdr->logcounter    = 0;
    sdr->moreptr       = 0;
    sdr->uid.u32[0]    = 0;
    sdr->uid.u32[1]    = 0;
    sdr->ProcessReply  = ProcessReply;
    sdr->AppCallback   = AppCallback;
    sdr->AppContext    = AppContext;
    sdr->rec           = 0;
    sdr->kacontext     = 0;

    if (flags & 0x4000)
    {
        DNSServiceOp** p = &(*ref)->next;       // Append ourselves to end of primary's list
        while (*p) p = &(*p)->next;
        *p = sdr;
        // Preincrement counter before we use it -- it helps with debugging if we know the all-zeroes ID should never appear
        if (++(*ref)->uid.u32[0] == 0) ++(*ref)->uid.u32[1];    // Carry into the upper half
        sdr->primary    = *ref;                                 // Set our primary pointer
        sdr->sockfd     = (*ref)->sockfd;                       // Inherit primary's socket
        sdr->validator  = (*ref)->validator;
        sdr->uid        = (*ref)->uid;
    }
    else
    {
        *ref = 0;
        sdr->sockfd    = socket(2, 1, 0);
        sdr->validator = sdr->sockfd ^ ValidatorBits;
        if (sdr->sockfd == dnssd_InvalidSocket)
        {
            syslog(LOG_WARNING, "dnssd_clientstub ConnectToServer: socket failed %d %s", dnssd_errno, dnssd_strerror(dnssd_errno));
            FreeDNSServiceOp(sdr);
            return -65539;
        }
        saddr.sin_family = 2;
        saddr.sin_addr   = inet_addr("127.0.0.1");
        saddr.sin_port   = htons(5354);

        while (1)
        {
            int err = connect(sdr->sockfd, (sockaddr*)&saddr, sizeof(saddr));
            if (!err) break;    // If we succeeded, return sdr
            // If we failed, then it may be because the daemon is still launching.
            NumTries++;
            if (NumTries < 4) Sleep(1000);
            else
            {
                closesocket(sdr->sockfd);
                FreeDNSServiceOp(sdr);
                return -65563;
            }
        }
    }

    *ref = sdr;
    return 0;
}
''')

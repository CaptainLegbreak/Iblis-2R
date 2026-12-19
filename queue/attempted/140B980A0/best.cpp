// poll() emulated with select(): the sockets are sorted into read, write and exception sets, select() waits, and
// each entry's returned events are filled in from the sets. With no socket to wait on it only sleeps.
typedef unsigned long long SOCKET_140B980A0;

struct PollFd_140B980A0
{
    SOCKET_140B980A0 fd;                    // 0x00
    short events;                           // 0x08
    short revents;                          // 0x0A
};

struct FdSet_140B980A0
{
    unsigned int fd_count;                  // 0x00
    SOCKET_140B980A0 fd_array[64];          // 0x08
};

struct TimeVal_140B980A0
{
    long tv_sec;                            // 0x00
    long tv_usec;                           // 0x04
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) void __stdcall WSASetLastError(int iError);
extern "C" __declspec(dllimport) int __stdcall select(int nfds, FdSet_140B980A0* readfds, FdSet_140B980A0* writefds,
                                                      FdSet_140B980A0* exceptfds, const TimeVal_140B980A0* timeout);
extern "C" __declspec(dllimport) int __stdcall __WSAFDIsSet(SOCKET_140B980A0 fd, FdSet_140B980A0* set);

#define INVALID_SOCKET_140B980A0 ((SOCKET_140B980A0)~0ull)
#define WSAEINVAL_140B980A0 10022

#define POLLRDNORM_140B980A0 0x0100
#define POLLRDBAND_140B980A0 0x0200
#define POLLIN_140B980A0 (POLLRDNORM_140B980A0 | POLLRDBAND_140B980A0)
#define POLLPRI_140B980A0 0x0400
#define POLLWRNORM_140B980A0 0x0010
#define POLLOUT_140B980A0 POLLWRNORM_140B980A0

#define FD_SET_140B980A0(fd, set) do { \
    unsigned int __i; \
    for (__i = 0; __i < (set)->fd_count; __i++) { \
        if ((set)->fd_array[__i] == (fd)) \
            break; \
    } \
    if (__i == (set)->fd_count) { \
        if ((set)->fd_count < 64) { \
            (set)->fd_array[__i] = (fd); \
            (set)->fd_count++; \
        } \
    } \
} while (0, 0)

// 0x0000000140B980A0
int sub_0000000140B980A0(PollFd_140B980A0* pFds, unsigned int nFds, long long nTimeout)
{
    bool bAny = false;
    if (pFds && nFds)
    {
        for (unsigned int i = 0; i < nFds; i++)
        {
            if (pFds[i].fd != INVALID_SOCKET_140B980A0)
            {
                bAny = true;
                break;
            }
        }
    }
    if (!bAny)
    {
        if (nTimeout == 0)
            return 0;
        if (nTimeout < 0)
        {
            WSASetLastError(WSAEINVAL_140B980A0);
            return -1;
        }
        Sleep(nTimeout < 0xFFFFFFFF ? (unsigned long)nTimeout : 0xFFFFFFFE);
        return 0;
    }

    FdSet_140B980A0 tRead;
    FdSet_140B980A0 tWrite;
    FdSet_140B980A0 tExcept;
    tRead.fd_count = 0;
    tWrite.fd_count = 0;
    tExcept.fd_count = 0;
    SOCKET_140B980A0 nMax = INVALID_SOCKET_140B980A0;
    for (unsigned int i = 0; i < nFds; i++)
    {
        PollFd_140B980A0* pFd = &pFds[i];
        pFd->revents = 0;
        if (pFd->fd == INVALID_SOCKET_140B980A0)
            continue;
        if (pFd->fd >= INVALID_SOCKET_140B980A0)
        {
            WSASetLastError(WSAEINVAL_140B980A0);
            return -1;
        }
        if (!(pFd->events & (POLLIN_140B980A0 | POLLOUT_140B980A0 | POLLPRI_140B980A0)))
            continue;
        nMax = pFd->fd > nMax ? pFd->fd : nMax;
        if (pFd->events & POLLIN_140B980A0)
            FD_SET_140B980A0(pFd->fd, &tRead);
        if (pFd->events & POLLOUT_140B980A0)
            FD_SET_140B980A0(pFd->fd, &tWrite);
        if (pFd->events & (POLLRDBAND_140B980A0 | POLLPRI_140B980A0))
            FD_SET_140B980A0(pFd->fd, &tExcept);
    }

    int nResult;
    if (tRead.fd_count == 0 && tWrite.fd_count == 0 && tExcept.fd_count == 0)
    {
        if (nTimeout == 0)
            nResult = 0;
        else if (nTimeout < 0)
        {
            WSASetLastError(WSAEINVAL_140B980A0);
            nResult = -1;
        }
        else
        {
            Sleep(nTimeout < 0xFFFFFFFF ? (unsigned long)nTimeout : 0xFFFFFFFE);
            nResult = 0;
        }
    }
    else
    {
        TimeVal_140B980A0 tTime;
        TimeVal_140B980A0* pTime = &tTime;
        if (nTimeout < 0)
            pTime = 0;
        else if (nTimeout > 0)
        {
            long long nSec = nTimeout / 1000;
            tTime.tv_usec = (long)((nTimeout % 1000) * 1000);
            tTime.tv_sec = (long)(nSec > 0x7FFFFFFF ? 0x7FFFFFFF : nSec);
        }
        else
        {
            tTime.tv_sec = 0;
            tTime.tv_usec = 0;
        }
        nResult = select((int)nMax + 1, tRead.fd_count ? &tRead : 0, tWrite.fd_count ? &tWrite : 0,
                         tExcept.fd_count ? &tExcept : 0, pTime);
    }
    if (nResult <= 0)
        return nResult;

    int nReady = 0;
    for (unsigned int i = 0; i < nFds; i++)
    {
        PollFd_140B980A0* pFd = &pFds[i];
        pFd->revents = 0;
        if (pFd->fd == INVALID_SOCKET_140B980A0)
            continue;
        if (__WSAFDIsSet(pFd->fd, &tRead))
        {
            if (pFd->events & POLLRDNORM_140B980A0)
                pFd->revents |= POLLRDNORM_140B980A0;
            if (pFd->events & POLLIN_140B980A0)
                pFd->revents |= POLLIN_140B980A0;
        }
        if (__WSAFDIsSet(pFd->fd, &tWrite) && (pFd->events & POLLOUT_140B980A0))
            pFd->revents |= POLLOUT_140B980A0;
        if (__WSAFDIsSet(pFd->fd, &tExcept))
        {
            if (pFd->events & POLLRDBAND_140B980A0)
                pFd->revents |= POLLRDBAND_140B980A0;
            if (pFd->events & POLLPRI_140B980A0)
                pFd->revents |= POLLPRI_140B980A0;
        }
        if (pFd->revents)
            nReady++;
    }
    return nReady;
}

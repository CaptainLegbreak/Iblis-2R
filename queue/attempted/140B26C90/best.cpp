// iblis: lang:c
// libcurl's Curl_rename (lib/rename.c, Windows, no UNICODE), with Curl_now and Curl_timediff (lib/timeval.c)
// inlined: retries MoveFileExA with MOVEFILE_REPLACE_EXISTING, sleeping 1 ms, for up to a second.
#include <windows.h>
#include <stdbool.h>

typedef long long timediff_t;
#define TIMEDIFF_T_MAX 0x7FFFFFFFFFFFFFFFLL
#define TIMEDIFF_T_MIN (-TIMEDIFF_T_MAX - 1)

struct curltime
{
    long long tv_sec;
    int tv_usec;
};

extern long long g_0000000142533678;    // 0x0000000142533678
extern bool g_0000000142533680;         // 0x0000000142533680

static struct curltime Curl_now_rename(void)
{
    struct curltime now;
    if (g_0000000142533680)
    {
        LARGE_INTEGER count;
        QueryPerformanceCounter(&count);
        now.tv_sec = (long long)(count.QuadPart / g_0000000142533678);
        now.tv_usec = (int)((count.QuadPart % g_0000000142533678) * 1000000 / g_0000000142533678);
    }
    else
    {
        DWORD milliseconds = GetTickCount();
        now.tv_sec = milliseconds / 1000;
        now.tv_usec = (milliseconds % 1000) * 1000;
    }
    return now;
}

static timediff_t Curl_timediff_rename(struct curltime newer, struct curltime older)
{
    timediff_t diff = (timediff_t)newer.tv_sec - older.tv_sec;
    if (diff >= (TIMEDIFF_T_MAX / 1000))
        return TIMEDIFF_T_MAX;
    else if (diff <= (TIMEDIFF_T_MIN / 1000))
        return TIMEDIFF_T_MIN;
    return diff * 1000 + (newer.tv_usec - older.tv_usec) / 1000;
}

// 0x0000000140B26C90
int Curl_rename(const char* oldpath, const char* newpath)
{
    /* rename() on Windows doesn't overwrite, so we can't use it here.
       MoveFileEx() will overwrite and is usually atomic, however it fails
       when there are open handles to the file. */
    const int max_wait_ms = 1000;
    struct curltime start = Curl_now_rename();
    for (;;)
    {
        timediff_t diff;
        if (MoveFileExA(oldpath, newpath, MOVEFILE_REPLACE_EXISTING))
            break;
        diff = Curl_timediff_rename(Curl_now_rename(), start);
        if (diff < 0 || diff > max_wait_ms)
            return 1;
        Sleep(1);
    }
    return 0;
}

#include <stdio.h>
#include <string.h>

// libcurl's progress_meter (lib/progress.c, MIT-style curl license).
int sub_0000000140B96840(FILE* pStream, const char* szFormat, ...);   // 0x0000000140B96840
int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0

// The library's time2str: the verified body of 0x0000000140B984D0, here because the caller was compiled knowing it (LTCG).
// 0x0000000140B984D0
static __declspec(noinline) void sub_0000000140B984D0(char* pBuffer, long long nSeconds)
{
    if (nSeconds <= 0)
    {
        memcpy(pBuffer, "--:--:--", 9);
        return;
    }
    long long nHours = (unsigned long long)nSeconds / 3600;
    if (nHours <= 99)
    {
        long long nMinutes = (nSeconds - nHours * 3600) / 60;
        sub_0000000140B966C0(pBuffer, 9, "%2I64d:%02I64d:%02I64d", nHours, nMinutes, nSeconds - (nHours * 60 + nMinutes) * 60);
        return;
    }
    long long nDays = (unsigned long long)nSeconds / 86400;
    if (nDays <= 999)
    {
        sub_0000000140B966C0(pBuffer, 9, "%3I64dd %02I64dh", nDays, (nSeconds - nDays * 86400) / 3600);
        return;
    }
    sub_0000000140B966C0(pBuffer, 9, "%7I64dd", nDays);
}

char* sub_0000000140B985F0(long long nBytes, char* pMax5);   // 0x0000000140B985F0

struct Progress_140B98E90
{
    long long nSizeDownload;            // 0xB40
    long long nSizeUpload;              // 0xB48
    long long nDownloaded;              // 0xB50
    long long nUploaded;                // 0xB58
    long long nCurrentSpeed;            // 0xB60
    int nWidth;                         // 0xB68
    int nFlags;                         // 0xB6C
    long long nTimeSpent;               // 0xB70
    long long nDownloadSpeed;           // 0xB78
    long long nUploadSpeed;             // 0xB80
};

struct CurlEasy_140B98E90
{
    char unk0x000[0x1D8];
    FILE* pErr;                       // 0x1D8  set.err
    char unk0x1E0[0xB40 - 0x1E0];
    Progress_140B98E90 progress;        // 0xB40
    char unk0xB88[0x1158 - 0xB88];
    long long nResumeFrom;              // 0x1158  state.resume_from
};

#define PGRS_UL_SIZE_KNOWN (1 << 5)
#define PGRS_DL_SIZE_KNOWN (1 << 6)
#define PGRS_HEADERS_OUT (1 << 7)

// Prints the progress table's header once and then its current line.
// 0x0000000140B98E90
void sub_0000000140B98E90(CurlEasy_140B98E90* data)
{
    char max5[6][10];
    long long dlpercen = 0;
    long long ulpercen = 0;
    long long total_percen = 0;
    long long total_transfer;
    long long total_expected_transfer;
    char time_left[10];
    char time_total[10];
    char time_spent[10];
    long long ulestimate = 0;
    long long dlestimate = 0;
    long long total_estimate;
    long long timespent = data->progress.nTimeSpent / 1000000;

    if (!(data->progress.nFlags & PGRS_HEADERS_OUT))
    {
        if (data->nResumeFrom)
            sub_0000000140B96840(data->pErr, "** Resuming transfer from byte position %I64d\n", data->nResumeFrom);
        sub_0000000140B96840(data->pErr,
                             "  %% Total    %% Received %% Xferd  Average Speed   "
                             "Time    Time     Time  Current\n"
                             "                                 Dload  Upload   "
                             "Total   Spent    Left  Speed\n");
        data->progress.nFlags |= PGRS_HEADERS_OUT;
    }

    if ((data->progress.nFlags & PGRS_UL_SIZE_KNOWN) && data->progress.nUploadSpeed > 0)
    {
        ulestimate = data->progress.nSizeUpload / data->progress.nUploadSpeed;
        if (data->progress.nSizeUpload > 10000)
            ulpercen = data->progress.nUploaded / (data->progress.nSizeUpload / 100);
        else if (data->progress.nSizeUpload > 0)
            ulpercen = (data->progress.nUploaded * 100) / data->progress.nSizeUpload;
    }

    if ((data->progress.nFlags & PGRS_DL_SIZE_KNOWN) && data->progress.nDownloadSpeed > 0)
    {
        dlestimate = data->progress.nSizeDownload / data->progress.nDownloadSpeed;
        if (data->progress.nSizeDownload > 10000)
            dlpercen = data->progress.nDownloaded / (data->progress.nSizeDownload / 100);
        else if (data->progress.nSizeDownload > 0)
            dlpercen = (data->progress.nDownloaded * 100) / data->progress.nSizeDownload;
    }

    total_estimate = ulestimate > dlestimate ? ulestimate : dlestimate;

    sub_0000000140B984D0(time_left, total_estimate > 0 ? (total_estimate - timespent) : 0);
    sub_0000000140B984D0(time_total, total_estimate);
    sub_0000000140B984D0(time_spent, timespent);

    total_expected_transfer = ((data->progress.nFlags & PGRS_UL_SIZE_KNOWN) ? data->progress.nSizeUpload : data->progress.nUploaded) +
                              ((data->progress.nFlags & PGRS_DL_SIZE_KNOWN) ? data->progress.nSizeDownload : data->progress.nDownloaded);

    total_transfer = data->progress.nDownloaded + data->progress.nUploaded;

    if (total_expected_transfer > 10000)
        total_percen = total_transfer / (total_expected_transfer / 100);
    else if (total_expected_transfer > 0)
        total_percen = (total_transfer * 100) / total_expected_transfer;

    sub_0000000140B96840(data->pErr, "\r%3I64d %s  %3I64d %s  %3I64d %s  %s  %s %s %s %s %s",
                         total_percen, sub_0000000140B985F0(total_expected_transfer, max5[2]),
                         dlpercen, sub_0000000140B985F0(data->progress.nDownloaded, max5[0]),
                         ulpercen, sub_0000000140B985F0(data->progress.nUploaded, max5[1]),
                         sub_0000000140B985F0(data->progress.nDownloadSpeed, max5[3]),
                         sub_0000000140B985F0(data->progress.nUploadSpeed, max5[4]),
                         time_total, time_spent, time_left,
                         sub_0000000140B985F0(data->progress.nCurrentSpeed, max5[5]));
    fflush(data->pErr);
}

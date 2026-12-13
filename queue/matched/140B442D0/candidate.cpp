struct Downloader_140B442D0
{
    char unk0x00[0xD8];
    volatile bool bStop;                    // 0xD8
};

void sub_0000000140BC7350(const char* szName);   // 0x0000000140BC7350
void sub_0000000140B45760(Downloader_140B442D0* pDownloader, void** ppState);   // 0x0000000140B45760

// 0x0000000140B442D0
unsigned int sub_0000000140B442D0(Downloader_140B442D0* pDownloader)
{
    sub_0000000140BC7350("TACT Curl Downloader Thread");
    do
    {
        void* pState;
        sub_0000000140B45760(pDownloader, &pState);
    }
    while (!pDownloader->bStop);

    return 0;
}

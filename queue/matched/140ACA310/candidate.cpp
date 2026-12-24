struct Downloader_140ACA310
{
    char unk0x00[0xD8];
    volatile bool bStop;                    // 0xD8
};

void sub_0000000140B4CEE0(const char* szName);   // 0x0000000140B4CEE0
void sub_0000000140ACB7A0(Downloader_140ACA310* pDownloader, void** ppState);   // 0x0000000140ACB7A0

// 0x0000000140ACA310
unsigned int sub_0000000140ACA310(Downloader_140ACA310* pDownloader)
{
    sub_0000000140B4CEE0("TACT Curl Downloader Thread");
    do
    {
        void* pState;
        sub_0000000140ACB7A0(pDownloader, &pState);
    }
    while (!pDownloader->bStop);

    return 0;
}

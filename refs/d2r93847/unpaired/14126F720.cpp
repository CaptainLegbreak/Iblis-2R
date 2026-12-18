struct sub_000000014126F720_Stream
{
    virtual void Virtual0();
    virtual void* Write(const char* pData, int nLength);
};

struct sub_000000014126F720_Self
{
    char _unk0x00[0x8];
    char nValue;                                     // +0x08
};

// 0x000000014126F720
void* sub_000000014126F720(sub_000000014126F720_Self* pSelf, sub_000000014126F720_Stream* pStream)
{
    char nValue = pSelf->nValue;
    return pStream->Write(&nValue, 1);
}

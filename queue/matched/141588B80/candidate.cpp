struct D2Stream141588B80Strc
{
    char* pPtr;                         // 0x00
    char* pBase;                        // 0x08
    int nCount;                         // 0x10
};

class __crt_stdio_stream
{
public:
    __crt_stdio_stream(D2Stream141588B80Strc* pStream) : _stream(pStream) {}

    D2Stream141588B80Strc* _stream;
};

template <typename Character>
int common_flush_and_write_nolock(int nChar, __crt_stdio_stream tStream);   // 0x0000000141599890

// Writes one character to the stream buffer, flushing when it is full (the runtime's
// _fputc_nolock with _flsbuf inlined).
// 0x0000000141588B80
int sub_0000000141588B80(int nChar, D2Stream141588B80Strc* pStream)
{
    if (--pStream->nCount < 0)
    {
        return common_flush_and_write_nolock<char>(nChar, __crt_stdio_stream(pStream));
    }

    *pStream->pPtr++ = (char)nChar;
    return nChar & 0xFF;
}

struct D2Stream1414FA460Strc
{
    char* pPtr;                         // 0x00
    char* pBase;                        // 0x08
    int nCount;                         // 0x10
};

class __crt_stdio_stream
{
public:
    __crt_stdio_stream(D2Stream1414FA460Strc* pStream) : _stream(pStream) {}

    D2Stream1414FA460Strc* _stream;
};

template <typename Character>
int common_flush_and_write_nolock(int nChar, __crt_stdio_stream tStream);   // 0x000000014150B1D0

// Writes one character to the stream buffer, flushing when it is full (the runtime's
// _fputc_nolock with _flsbuf inlined).
// 0x00000001414FA460
int sub_00000001414FA460(int nChar, D2Stream1414FA460Strc* pStream)
{
    if (--pStream->nCount < 0)
    {
        return common_flush_and_write_nolock<char>(nChar, __crt_stdio_stream(pStream));
    }

    *pStream->pPtr++ = (char)nChar;
    return nChar & 0xFF;
}

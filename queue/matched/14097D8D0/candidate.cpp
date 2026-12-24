typedef unsigned char FT_Byte;

// FreeType AFM_StreamRec (afmparse.c)
struct AFM_StreamRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
    int status;                             // 0x18
};
typedef AFM_StreamRec_FT* AFM_Stream;

enum
{
    AFM_STREAM_STATUS_NORMAL,
    AFM_STREAM_STATUS_EOC,
    AFM_STREAM_STATUS_EOL,
    AFM_STREAM_STATUS_EOF
};

#define EOF (-1)
#define AFM_IS_NEWLINE(ch) ((ch) == '\r' || (ch) == '\n')
#define AFM_IS_EOF(ch) ((ch) == EOF || (ch) == '\x1a')
#define AFM_IS_SPACE(ch) ((ch) == ' ' || (ch) == '\t')
#define AFM_IS_SEP(ch) ((ch) == ';')
#define AFM_GETC() (((stream)->cursor < (stream)->limit) ? *(stream)->cursor++ : EOF)
#define AFM_STREAM_KEY_BEGIN(stream) (char*)((stream)->cursor - 1)
#define AFM_STATUS_EOC(stream) ((stream)->status >= AFM_STREAM_STATUS_EOC)
#define AFM_STATUS_EOL(stream) ((stream)->status >= AFM_STREAM_STATUS_EOL)

// FreeType afm_stream_skip_spaces (afmparse.c)
static __forceinline int afm_stream_skip_spaces(AFM_Stream stream)
{
    int ch = 0; /* make stupid compiler happy */

    if (AFM_STATUS_EOC(stream))
        return ';';

    while (1)
    {
        ch = AFM_GETC();
        if (!AFM_IS_SPACE(ch))
            break;
    }

    if (AFM_IS_NEWLINE(ch))
        stream->status = AFM_STREAM_STATUS_EOL;
    else if (AFM_IS_SEP(ch))
        stream->status = AFM_STREAM_STATUS_EOC;
    else if (AFM_IS_EOF(ch))
        stream->status = AFM_STREAM_STATUS_EOF;

    return ch;
}



// FreeType afm_stream_read_one (afmparse.c)
// 0x000000014097D8D0
char* sub_000000014097D8D0(AFM_Stream stream)
{
    char* str;

    afm_stream_skip_spaces(stream);
    if (AFM_STATUS_EOC(stream))
        return 0;

    str = AFM_STREAM_KEY_BEGIN(stream);

    while (1)
    {
        int ch = AFM_GETC();

        if (AFM_IS_SPACE(ch))
            break;
        else if (AFM_IS_NEWLINE(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOL;
            break;
        }
        else if (AFM_IS_SEP(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOC;
            break;
        }
        else if (AFM_IS_EOF(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOF;
            break;
        }
    }

    return str;
}

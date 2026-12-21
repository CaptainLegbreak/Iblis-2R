#include "/home/claude/scripts/ft/afmstream.h"

// FreeType afm_stream_read_one (afmparse.c)
// 0x00000001409F04E0
char* sub_00000001409F04E0(AFM_Stream stream)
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

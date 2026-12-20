// jsoncpp 0.x StyledWriter::writeCommentBeforeValue: document_ += normalizeEOL(root.getComment(commentBefore)); "\n".
#include <cstring>

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

struct String_141531790;
String_141531790* sub_00000001407C3660(String_141531790* pThis, const char* pData, unsigned long long nSize);   // 0x00000001407C3660
struct String_141531790
{
    char aBuf[16];                          // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18

    String_141531790(const char* sz)
    {
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
        sub_00000001407C3660(this, sz, strlen(sz));
    }
    String_141531790()
    {
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
    ~String_141531790()
    {
        if (nRes >= 16)
            sub_00000001407C3A90(*(char**)aBuf, nRes + 1);
    }
    const char* c_str() const
    {
        return nRes >= 16 ? *(char* const*)aBuf : aBuf;
    }
    String_141531790& operator+=(const String_141531790& tOther);
    String_141531790& operator+=(const char* sz);
};

void sub_0000000141532C90(String_141531790* pThis, unsigned long long nCapacity);   // 0x0000000141532C90
void sub_00000001407C44D0(String_141531790* pThis, char c);   // 0x00000001407C44D0
String_141531790* sub_0000000140BC1380(String_141531790* pThis, const char* pData, unsigned long long nSize);   // 0x0000000140BC1380

inline String_141531790& String_141531790::operator+=(const String_141531790& tOther)
{
    return *sub_0000000140BC1380(this, tOther.c_str(), tOther.nSize);
}
inline String_141531790& String_141531790::operator+=(const char* sz)
{
    return *sub_0000000140BC1380(this, sz, strlen(sz));
}

struct CommentInfo_141531790
{
    char* comment_;                         // 0x00
};

struct Value_141531790
{
    char pad00[0x10];
    CommentInfo_141531790* comments_;       // 0x10

    bool hasComment(int placement) const
    {
        return comments_ != nullptr && comments_[placement].comment_ != nullptr;
    }
    String_141531790 getComment(int placement) const;
};

inline String_141531790 Value_141531790::getComment(int placement) const
{
    return String_141531790(comments_[placement].comment_);
}

static String_141531790 normalizeEOL(const String_141531790& text)
{
    String_141531790 normalized;
    sub_0000000141532C90(&normalized, text.nSize);
    const char* begin = text.c_str();
    const char* end = begin + text.nSize;
    const char* current = begin;
    while (current != end)
    {
        char c = *current++;
        if (c == '\r')
        {
            if (*current == '\n')
                ++current;
            sub_00000001407C44D0(&normalized, '\n');
        }
        else
            sub_00000001407C44D0(&normalized, c);
    }
    return normalized;
}

struct StyledWriter_141531790
{
    char pad00[0x20];
    String_141531790 document_;             // 0x20

    void writeCommentBeforeValue(const Value_141531790& root);
};

// 0x0000000141531790
void StyledWriter_141531790::writeCommentBeforeValue(const Value_141531790& root)
{
    if (!root.hasComment(0))
        return;
    document_ += normalizeEOL(root.getComment(0));
    document_ += "\n";
}

// jsoncpp 0.x StyledWriter::writeCommentBeforeValue: document_ += normalizeEOL(root.getComment(commentBefore)); "\n".
#include <cstring>

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

struct String_1414A3150;
String_1414A3150* sub_0000000140752A90(String_1414A3150* pThis, const char* pData, unsigned long long nSize);   // 0x0000000140752A90
struct String_1414A3150
{
    char aBuf[16];                          // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18

    String_1414A3150(const char* sz)
    {
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
        sub_0000000140752A90(this, sz, strlen(sz));
    }
    String_1414A3150()
    {
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
    ~String_1414A3150()
    {
        if (nRes >= 16)
            sub_0000000140752EC0(*(char**)aBuf, nRes + 1);
    }
    const char* c_str() const
    {
        return nRes >= 16 ? *(char* const*)aBuf : aBuf;
    }
    String_1414A3150& operator+=(const String_1414A3150& tOther);
    String_1414A3150& operator+=(const char* sz);
};

void sub_00000001414A4650(String_1414A3150* pThis, unsigned long long nCapacity);   // 0x00000001414A4650
void sub_0000000140753900(String_1414A3150* pThis, char c);   // 0x0000000140753900
String_1414A3150* sub_0000000140B47040(String_1414A3150* pThis, const char* pData, unsigned long long nSize);   // 0x0000000140B47040

inline String_1414A3150& String_1414A3150::operator+=(const String_1414A3150& tOther)
{
    return *sub_0000000140B47040(this, tOther.c_str(), tOther.nSize);
}
inline String_1414A3150& String_1414A3150::operator+=(const char* sz)
{
    return *sub_0000000140B47040(this, sz, strlen(sz));
}

struct CommentInfo_1414A3150
{
    char* comment_;                         // 0x00
};

struct Value_1414A3150
{
    char pad00[0x10];
    CommentInfo_1414A3150* comments_;       // 0x10

    bool hasComment(int placement) const
    {
        return comments_ != nullptr && comments_[placement].comment_ != nullptr;
    }
    String_1414A3150 getComment(int placement) const;
};

inline String_1414A3150 Value_1414A3150::getComment(int placement) const
{
    return String_1414A3150(comments_[placement].comment_);
}

static String_1414A3150 normalizeEOL(const String_1414A3150& text)
{
    String_1414A3150 normalized;
    sub_00000001414A4650(&normalized, text.nSize);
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
            sub_0000000140753900(&normalized, '\n');
        }
        else
            sub_0000000140753900(&normalized, c);
    }
    return normalized;
}

struct StyledWriter_1414A3150
{
    char pad00[0x20];
    String_1414A3150 document_;             // 0x20

    void writeCommentBeforeValue(const Value_1414A3150& root);
};

// 0x00000001414A3150
void StyledWriter_1414A3150::writeCommentBeforeValue(const Value_1414A3150& root)
{
    if (!root.hasComment(0))
        return;
    document_ += normalizeEOL(root.getComment(0));
    document_ += "\n";
}

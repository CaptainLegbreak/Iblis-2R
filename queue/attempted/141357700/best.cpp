#include <cstring>

struct Obj_141358340
{
    char pad[0x40];
    void** ppFirst;
    char pad2[0x58 - 0x40 - 8];
    int* pCount;
};
long long sub_0000000141358340(Obj_141358340* p);   // 0x0000000141358340

class Streambuf_141357700
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int overflow(int nChar);

    long long xsputn(const char* pText, long long nCount);

    char _unk0x08[0x38];                    // 0x08
    char** ppNext;                          // 0x40  _IPnext
    char _unk0x48[0x10];                    // 0x48
    int* pCount;                            // 0x58  _IPcount

    long long _Pnavail() { return sub_0000000141358340((Obj_141358340*)this); }
    char* pptr() const { return *ppNext; }
    void pbump(int nOff) { *pCount -= nOff; *ppNext += nOff; }
};

// std::basic_streambuf<char>::xsputn (the toolset's STL): copies what fits into the put area, and sends the rest
// one character at a time through overflow until it fails.
// 0x0000000141357700
long long Streambuf_141357700::xsputn(const char* _Ptr, long long _Count)
{
    const long long _Start_count = _Count;
    while (0 < _Count)
    {
        long long _Size = _Pnavail();
        if (0 < _Size)
        {
            if (_Size > _Count) _Size = _Count;
            memcpy(pptr(), _Ptr, (size_t)_Size);
            _Ptr += _Size;
            _Count -= _Size;
            pbump((int)_Size);
        }
        else if (overflow((unsigned char)*_Ptr) == -1)
        {
            break;
        }
        else
        {
            ++_Ptr;
            --_Count;
        }
    }
    return _Start_count - _Count;
}

// std::getline for char, as Json's stream operator uses it: the library's own code (MSVC 14.28, <string>).
// iblis: std:c++17
// iblis: eh:sc

#include <istream>
#include <string>

// The parts of the library that the game calls through shared copies.
template <> void std::string::push_back(char c);   // 0x0000000140753900
void clear(void* pStream, int nState);   // 0x00000001412CD220
template <> __forceinline void std::basic_ios<char>::clear(iostate nState, bool) { ::clear(this, nState); }
struct Ostream_14130DFD0;
Ostream_14130DFD0* sub_000000014130DE30(Ostream_14130DFD0* pThis);   // 0x000000014130DE30
template <> __forceinline std::ostream& std::ostream::flush() { return *reinterpret_cast<std::ostream*>(sub_000000014130DE30(reinterpret_cast<Ostream_14130DFD0*>(this))); }

// basic_istream's _Ipfx with its only argument here, true: no whitespace is skipped.
template <> __forceinline bool std::istream::_Ipfx(bool)
{
    if (!this->good())
    {
        this->setstate(std::ios_base::failbit);
        return false;
    }
    std::ostream* const pTied = this->tie();
    if (pTied)
        pTied->flush();
    return this->good();
}

// The library's istream::sentry, written out. Its destructor is not noexcept here, as the image has no
// extra nop after the last call.
struct Sentry_1414A7AE0
{
    std::istream& _Myistr;
    bool _Ok;

    __forceinline Sentry_1414A7AE0(std::istream& tStream, bool bNoSkip)
        : _Myistr(tStream)
    {
        std::streambuf* const pBuffer = _Myistr.rdbuf();
        if (pBuffer)
            pBuffer->_Lock();
        _Ok = _Myistr._Ipfx(bNoSkip);
    }
    __forceinline ~Sentry_1414A7AE0() noexcept(false)
    {
        std::streambuf* const pBuffer = _Myistr.rdbuf();
        if (pBuffer)
            pBuffer->_Unlock();
    }
};

// 0x00000001414A7AE0
std::istream& sub_00000001414A7AE0(std::istream& tStream, std::string& tText, char cGiven)
{
    // The one caller asks for EOF, which whole-program optimization put in here; the parameter keeps its home slot.
    // The empty loop is non-original: it only delays the constant until after the parameter has its slot.
    int nCount = 0;
    int& nTwice = nCount;
    for (; nTwice < 2; ++nTwice)
    {
    }
    const char cDelimiter = nTwice == 2 ? (char)EOF : cGiven;

    typedef std::char_traits<char> _Traits;
    std::ios_base::iostate _State = std::ios_base::goodbit;
    bool _Changed = false;
    const Sentry_1414A7AE0 _Ok(tStream, true);
    if (_Ok._Ok)
    {
        try
        {
            tText.erase();
            const _Traits::int_type _Metadelim = _Traits::to_int_type(cDelimiter);
            _Traits::int_type _Meta = tStream.rdbuf()->sgetc();
            for (;; _Meta = tStream.rdbuf()->snextc())
            {
                if (_Traits::eq_int_type(_Traits::eof(), _Meta))
                {
                    _State |= std::ios_base::eofbit;
                    break;
                }
                else if (_Traits::eq_int_type(_Meta, _Metadelim))
                {
                    _Changed = true;
                    tStream.rdbuf()->sbumpc();
                    break;
                }
                else if (tText.max_size() <= tText.size())
                {
                    _State |= std::ios_base::failbit;
                    break;
                }
                else
                {
                    tText += _Traits::to_char_type(_Meta);
                    _Changed = true;
                }
            }
        }
        catch (...)
        {
            tStream.setstate(std::ios_base::badbit, true);
        }
    }
    if (!_Changed)
        _State |= std::ios_base::failbit;
    tStream.setstate(_State);
    return tStream;
}

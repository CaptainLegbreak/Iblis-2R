# settings of a bool member (0x80 bytes) and how they are joined; text pieces for hand-made candidates
import sys; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
import join,rgen,re
FREE='''typedef void (*Free_141CF8068)(void* pMemory, int nFlags);
extern Free_141CF8068 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

'''
LIST='''// Values paired with the names an editor shows for them.
struct Entry
{
    void* aValues[2];                   // 0x00
};

struct EntryArray
{
    Entry* pData;                       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    EntryArray() : pData(0), nSize(0), nCapacity(0) {}
    __forceinline ~EntryArray()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
            pData = 0;
        }
    }
};

'''
MOV=lambda x,n='': '        const __m128i tNone%s = {};\n        _mm_storeu_si128((__m128i*)&%s, tNone%s);\n'%(x,'tHandler'+x if x!='58' else 'szCaption',x)
BOOL='''// The settings of an on/off member: also whether it is read only, hidden or transposed.
struct SwitchSettings : Settings
{
    bool b68;                           // 0x68
    bool b69;                           // 0x69
    bool b6A;                           // 0x6A
    EntryArray tEntries;                // 0x70

    explicit SwitchSettings(bool b6AIn) : b6A(b6AIn)
    {
        nFlags = 4;
        p60 = &tEntries;
    }
    SwitchSettings(const SwitchSettings& tOther);   // 0x0000000140E83520

    // These settings joined with others, as a new object.
    SwitchSettings With(const Settings& tOther) const
    {
        SwitchSettings tResult(*this);
        sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tOther);
        return tResult;
    }
};

'''

# settings of a bool member (0x80 bytes) and how they are joined; text pieces for hand-made candidates
import sys; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
import join,rgen,re
FREE='''typedef void (*Free_141DE7278)(void* pMemory, int nFlags);
extern Free_141DE7278 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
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
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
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
    SwitchSettings(const SwitchSettings& tOther);   // 0x0000000140F07850

    // These settings joined with others, as a new object.
    SwitchSettings With(const Settings& tOther) const
    {
        SwitchSettings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
};

'''

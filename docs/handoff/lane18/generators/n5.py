from atom import w,W
import re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
# 14111F640
v='14111F640'; s=open(f'{W}1410F13F0/c0.cpp').read().replace('1410F13F0',v)
i=s.index('inline void Notify_'); j=s.index('struct IAllocator_415AEB00')
s=s[:i]+f'''struct Key_1410F8740
{{
    unsigned long long nValue;
}};
void sub_000000014114DC20(Target_1410F8740* pTarget, const Key_1410F8740* pKey);   // 0x000000014114DC20

inline void Remove_{v}(int nChannel, unsigned long long nId)
{{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {{
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
        {{
            Key_1410F8740 tKey = {{ nId }};
            sub_000000014114DC20(pTarget, &tKey);
        }}
    }}
}}

'''+s[j:]
s=re.sub(r'// Argument 3 is unused.*\nvoid sub_000000014114D8B0.*\n','',s)
i=s.index(f'struct Lock_{v}'); j=s.index('extern const char g_000000014176C5F0'); k=s.index('struct FunctionImplBase'); s=s[:i]+s[k:]
i=s.index('// Two messages, the key and the value.'); j=s.index(f'struct CallbackNode_{v}'); s=s[:i]+s[j:]
s=s.replace('void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0\n','')
i=s.index('\nstruct SRWLOCK'); 
s=s[:i]+f'''
struct Owner_{v}
{{
    char aUnknown00[0x30];
    Map_{v}<CallbackNode_{v}> tCallbacks;   // 0x30
    char aUnknown48[0x50 - 0x48];
    CRITICAL_SECTION tLock;                 // 0x50

    void sub_0000000{v}(int nChannel);
}};

// Takes back the notification callback from the channel with this id and drops every callback kept here.
// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(int nChannel)
{{
    Remove_{v}(nChannel, 0x2362BECDC0000001ull);
    EnterCriticalSection(&tLock);
    tCallbacks.Clear();
    LeaveCriticalSection(&tLock);
}}
'''
w(v,'a0',s)

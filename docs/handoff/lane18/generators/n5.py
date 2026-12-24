from atom import w,W
import re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
# 14109AF10
v='14109AF10'; s=open(f'{W}14106D110/c0.cpp').read().replace('14106D110',v)
i=s.index('inline void Notify_'); j=s.index('struct IAllocator_415AEB00')
s=s[:i]+f'''struct Key_1410743A0
{{
    unsigned long long nValue;
}};
void sub_00000001410C95E0(Target_1410743A0* pTarget, const Key_1410743A0* pKey);   // 0x00000001410C95E0

inline void Remove_{v}(int nChannel, unsigned long long nId)
{{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {{
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
        {{
            Key_1410743A0 tKey = {{ nId }};
            sub_00000001410C95E0(pTarget, &tKey);
        }}
    }}
}}

'''+s[j:]
s=re.sub(r'// Argument 3 is unused.*\nvoid sub_00000001410C9270.*\n','',s)
i=s.index(f'struct Lock_{v}'); j=s.index('extern const char g_000000014167F0C8'); k=s.index('struct FunctionImplBase'); s=s[:i]+s[k:]
i=s.index('// Two messages, the key and the value.'); j=s.index(f'struct CallbackNode_{v}'); s=s[:i]+s[j:]
s=s.replace('void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0\n','')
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

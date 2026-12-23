def h(a): return '%016X'%a
def guard(ax,why):
    d=f'''
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: {why}
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end.'''
    if ax: d+=f''' The object's destructor runs from the function handed to atexit,
// 0x{h(ax)}, which only stands here by its address and is matched as a function of its own.'''
    return d+'''
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
'''
def block(g,inner,ind='    '):
    G='g_'+h(g)
    return f'''{ind}if ({G} > _Init_thread_epoch)
{ind}{{
{ind}    _Init_thread_header(&{G});
{ind}    if ({G} == -1)
{ind}    {{
{inner}{ind}        crt::_Init_thread_footer(&{G});
{ind}    }}
{ind}}}
'''

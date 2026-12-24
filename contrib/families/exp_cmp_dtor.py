"""Cloud experiment: compile cmp-dtor source shapes and print their exact assembly."""
import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from common import compile_unit, Obj
import capstone

ALLOC = '''
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
'''
GLOBALS = '''
extern void* g_00000001418E5298;   // 0x00000001418E5298
extern long long g_00000001418E52A8;   // 0x00000001418E52A8
'''
MARK = '// 0x000000014151ED40\n'

VARIANTS = {
    'baseline_early_return': ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 < 0)
        return;
    void* pData = g_00000001418E5298;
    sub_0000000140B3AC60()->Free(pData);
}
''',
    'explicit_return_after_free': ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 < 0)
        return;
    void* pData = g_00000001418E5298;
    sub_0000000140B3AC60()->Free(pData);
    return;
}
''',
    'guarded_with_return': ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 >= 0)
    {
        void* pData = g_00000001418E5298;
        sub_0000000140B3AC60()->Free(pData);
        return;
    }
}
''',
    'inline_helper_globals': ALLOC + GLOBALS + '''
inline void FreeGlobal()
{
    if (g_00000001418E52A8 < 0)
        return;
    void* pData = g_00000001418E5298;
    sub_0000000140B3AC60()->Free(pData);
}
''' + MARK + '''void sub_000000014151ED40()
{
    FreeGlobal();
}
''',
    'inline_helper_no_args_guarded': ALLOC + GLOBALS + '''
inline void FreeGlobal()
{
    if (g_00000001418E52A8 >= 0)
    {
        void* pData = g_00000001418E5298;
        sub_0000000140B3AC60()->Free(pData);
    }
}
''' + MARK + '''void sub_000000014151ED40()
{
    FreeGlobal();
}
''',
    'inline_free_pointer_param': ALLOC + GLOBALS + '''
inline void FreeIt(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}
''' + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 < 0)
        return;
    void* pData = g_00000001418E5298;
    FreeIt(pData);
}
''',
    'getallocator_reference': ALLOC + GLOBALS + '''
IAllocator& GetAllocator();
''' + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 < 0)
        return;
    void* pData = g_00000001418E5298;
    GetAllocator().Free(pData);
}
''',
    'noreturn_free': '''
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void __declspec(noreturn) Free(void* pMemory);
};
IAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_00000001418E5298;   // 0x00000001418E5298
extern long long g_00000001418E52A8;   // 0x00000001418E52A8
''' + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 < 0)
        return;
    void* pData = g_00000001418E5298;
    sub_0000000140B3AC60()->Free(pData);
}
''',
    'volatile_locals': ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 < 0)
        return;
    volatile void* pData = g_00000001418E5298;
    sub_0000000140B3AC60()->Free(const_cast<void*>(pData));
}
''',
    'global_object_inline_dtor': ALLOC + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
Buffer g_buffer;
''',
    'global_object_dtor_early_return': ALLOC + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    ~Buffer()
    {
        if (nCapacity < 0)
            return;
        void* pMemory = pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
};
Buffer g_buffer;
''',
    'global_object_dtor_out_of_line': ALLOC + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    ~Buffer();
};
Buffer g_buffer;
Buffer::~Buffer()
{
    if (nCapacity >= 0)
    {
        void* pMemory = pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
''',
    'global_object_member_no_dtor': ALLOC + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
Buffer g_buffer;
''',
    'member_function_global': ALLOC + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    void Release();
};
extern Buffer g_00000001418E5298;
''' + MARK + '''void Buffer::Release()
{
    if (g_00000001418E52A8 >= 0)
    {
        void* pData = g_00000001418E5298;
        sub_0000000140B3AC60()->Free(pData);
    }
}
''',
    'struct_dtor_call_helper': ALLOC + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;
};
inline void FreeBuffer(Buffer* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
extern Buffer g_00000001418E5298;
''' + MARK + '''void sub_000000014151ED40()
{
    FreeBuffer(&g_00000001418E5298);
}
''',
    'local_raii_guard': ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_00000001418E52A8 >= 0)
            {
                void* pData = g_00000001418E5298;
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
''',
    'do_while': ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    do
    {
        if (g_00000001418E52A8 < 0)
            break;
        void* pData = g_00000001418E5298;
        sub_0000000140B3AC60()->Free(pData);
    } while (0);
}
''',
    'if_else_empty': ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 >= 0)
    {
        void* pData = g_00000001418E5298;
        sub_0000000140B3AC60()->Free(pData);
    }
    else
    {
    }
}
''',
    'cxx17_early_return': '// iblis: std:c++17\n' + ALLOC + GLOBALS + MARK + '''void sub_000000014151ED40()
{
    if (g_00000001418E52A8 < 0)
        return;
    void* pData = g_00000001418E5298;
    sub_0000000140B3AC60()->Free(pData);
}
''',
}

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
os.makedirs('work/exp', exist_ok=True)
for name, src in VARIANTS.items():
    path = os.path.join('work', 'exp', name + '.cpp')
    open(path, 'w').write(src)
    obj_path = path[:-4] + '.obj'
    if os.path.exists(obj_path):
        os.remove(obj_path)
    ok, out = compile_unit(path, obj_path)
    print('===== %s: compile %s' % (name, 'ok' if ok else 'FAILED'))
    if not ok:
        print(out[-600:])
        continue
    obj = Obj(obj_path)
    for f in obj.functions():
        sec, start, end = obj.extent(f)
        data = sec['data'][start:end]
        print('--- %s (%d bytes)' % (f['name'], len(data)))
        for i in md.disasm(data, 0):
            print('  %02X: %-8s %s' % (i.address, i.mnemonic, i.op_str))

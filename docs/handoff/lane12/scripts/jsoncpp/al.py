import re,sys
AL='''void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0

// The standard allocator as the game links it: new inlined, delete through one shared copy.
template<class T>
struct NodeAllocator
{
    typedef T value_type;
    NodeAllocator() noexcept {}
    template<class U> NodeAllocator(const NodeAllocator<U>&) noexcept {}
    __forceinline T* allocate(size_t nCount) { return static_cast<T*>(GetAllocator()->Allocate(nCount * sizeof(T), 16)); }
    __forceinline void deallocate(T* p, size_t nCount) noexcept { sub_0000000140752EC0(p, nCount * sizeof(T)); }
};
template<class T, class U> bool operator==(const NodeAllocator<T>&, const NodeAllocator<U>&) noexcept { return true; }
template<class T, class U> bool operator!=(const NodeAllocator<T>&, const NodeAllocator<U>&) noexcept { return false; }

'''
for va in sys.argv[1:]:
    p='/home/claude/iblis-2r/work/%s/candidate.cpp'%va; s=open(p).read()
    if 'NodeAllocator' in s: continue
    s=s.replace('enum ValueType\n',AL+'enum ValueType\n',1)
    s=s.replace('typedef std::map<CZString, JsonValue_1412DD920> ObjectValues;','typedef std::map<CZString, JsonValue_1412DD920, std::less<CZString>, NodeAllocator<std::pair<const CZString, JsonValue_1412DD920>>> ObjectValues;')
    open(p,'w').write(s)

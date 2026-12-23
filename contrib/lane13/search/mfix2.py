import re,os,sys
for v in sys.argv[1:]:
    p=f'/home/claude/iblis-2r/work/{v}/'
    s=open(p+'ok.cpp').read()
    i=s.index("// google::protobuf::RepeatedPtrField<T> (2.6), its"); j=s.index("struct RepeatedField_",i); k=s.index("\n};\n",j)+4
    b=s[j:k]; N=re.match(r"struct (\w+)",b)[1]
    m=re.search(r"Merge\(other\.Get\(i\), \((\w+)\*\)(sub_\w+)\(\((\w+)\*\)this\)\);",b)
    if not m: print(v,'no'); continue
    T,F,P=m.groups(); line=re.search(r"#line .*",b)[0]
    n=f'''struct {N}
{{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static {T}* cast(void* element) {{ return reinterpret_cast<{T}*>(element); }}
    static void Merge(const {T}& from, {T}* to) {{ to->MergeFrom(from); }}
    const {T}& Get(int index) const {{ return *cast(elements_[index]); }}
    {T}* Add() {{ return reinterpret_cast<{T}*>({F}(reinterpret_cast<{P}*>(this))); }}
    void Reserve(int new_size) {{ reinterpret_cast<Array_140A692E0*>(this)->Reserve(new_size); }}

    void MergeFrom(const {N}& other) {{ MergeFromBase(other); }}

    void MergeFromBase(const {N}& other)
    {{
{line}
        GOOGLE_CHECK_NE(&other, this);
        Reserve(current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {{
            Merge(other.Get(i), Add());
        }}
    }}
}};
'''
    t=s[:i]+"// google::protobuf::RepeatedPtrField<T> (2.6).\n"+n+s[k:]
    open(p+'oa.cpp','w').write(t)
    a='''    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;             // set: pData is the local buffer
'''
    if a in t:
        u=t.replace(a,"    unsigned long long nCapacity;\n").replace("        nCapacity = 15;\n        bInline = 1;\n","        nCapacity = 0x800000000000000full;\n").replace("if (!bInline)","if ((long long)nCapacity >= 0)")
        open(p+'ob.cpp','w').write(u)
    print(v,'ok')

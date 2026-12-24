union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct CompareObject_140BD5D30
{
    virtual void Destroy(int);
    virtual int Compare(void*, void* const*);
};
struct Comparator_140BD5D30
{
    Tagged14005F1C0 tag;
    char inlineStorage[32];
    CompareObject_140BD5D30* Get()
    {
        if (tag.bHeap)
            return (CompareObject_140BD5D30*)(tag.nValue & ~1ull);
        return (CompareObject_140BD5D30*)this;
    }
    int Compare(void* key, void* const* element)
    {
        return Get()->Compare(key, element);
    }
    ~Comparator_140BD5D30()
    {
        auto object = Get();
        if (object)
        {
            object->Destroy(0);
            sub_000000014005EF70(&tag);
        }
    }
};
struct Array_140BD5D30
{
    void** data;
    unsigned long long count;
};
// Finds the first matching sorted element and consumes the by-value comparison callable.
// 0x0000000140BD5D30
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare)
{
    bool found = false;
    outputIndex = 0;
    unsigned long long low = 0, high = a->count;
    if (high)
    {
        do
        {
            unsigned long long midLocal = (low + high) >> 1;
            unsigned long long& mid = midLocal;
            void* element = a->data[mid];
            int result = compare.Compare(key, &element);
            if (result == 2)
            {
                low = mid + 1;
                outputIndex = low;
            }
            else if (result == 1)
            {
                outputIndex = mid;
                found = true;
                while (mid)
                {
                    element = a->data[mid - 1];
                    if (compare.Compare(key, &element) != 1)
                        break;
                    mid = outputIndex - 1;
                    outputIndex = mid;
                }
                output = a->data[outputIndex];
                break;
            }
            else
                high = mid;
        } while (low != high);
    }
    return found;
}

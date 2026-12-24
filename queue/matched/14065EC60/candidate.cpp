typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_14065EC60
{
	int nId;
	Handle_14065EC60(Handle_14065EC60&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_14065EC60();
};

struct Result_14065EC60
{
	void* p;
	~Result_14065EC60();
};

struct Inner_14065EC60
{
	Result_14065EC60 Add(Handle_14065EC60 tHandle);   // 0x000000014065E540
};

struct Outer_14065EC60
{
	char pad00[8];
	Inner_14065EC60 tInner;   // +0x08
	Result_14065EC60 Add(Handle_14065EC60&& tHandle);
};

// 0x000000014065EC60
Result_14065EC60 Outer_14065EC60::Add(Handle_14065EC60&& tHandle)
{
	return tInner.Add(Move(tHandle));
}

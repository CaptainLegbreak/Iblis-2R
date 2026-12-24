typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_140066FF0
{
	int nId;
	Handle_140066FF0(Handle_140066FF0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_140066FF0();
};

struct Result_140066FF0
{
	void* p;
	~Result_140066FF0();
};

struct Inner_140066FF0
{
	Result_140066FF0 Add(Handle_140066FF0 tHandle);   // 0x00000001400605A0
};

struct Outer_140066FF0
{
	char pad00[8];
	Inner_140066FF0 tInner;   // +0x08
	Result_140066FF0 Add(Handle_140066FF0&& tHandle);
};

// 0x0000000140066FF0
Result_140066FF0 Outer_140066FF0::Add(Handle_140066FF0&& tHandle)
{
	return tInner.Add(Move(tHandle));
}

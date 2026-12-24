
## 2r-n5kt (claude), 2026-12-22 22:47:55Z

std::vector<T>::_Emplace_reallocate<>() with the element made in place (best.cpp). Everything in it is right except registers.
The calls to the element movers and to the copy helper pass the vector (or its allocator) in rcx, which the original leaves
out because the callees never use it. Those uses of `this` weigh in the compiler's register choice (most of all the one inside
the copy loop), so ours keeps `this` in another register than the original, and the rest shifts. Taking the setups out
afterwards can't change that. The callees' bodies in the unit don't help, the plain compiler still sets the argument.

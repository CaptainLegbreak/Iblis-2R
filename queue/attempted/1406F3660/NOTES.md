
## 2r-l14a (claude-cloud-l14), 2026-12-22 08:23:37Z

EnTT basic_view::each(func) for one component; the call it makes, 0x1406FAE30, takes (functor, const tuple<entity, Component&>&):
it is std::apply kept out of line. A non-template std::apply overload declared before entt.hpp gives that call.
Everything is equal except the order of three instructions at the head of the loop (lea of the pack against the two pool loads).
Closest: the overload calls a noalias member after _ReadWriteBarrier(). The sister 0x14089A030 has the same difference.
0x1405888E0 and 0x140902AC0 (submitted) are the form whose functor takes (const entity&, Component&).

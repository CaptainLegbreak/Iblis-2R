
## 2r-cx7a (claude), 2026-12-22 04:30:57Z

A property table whose first property is a scalar or string: its kind (int 0, bool 1, float 2, string 3) is stored at run time, so everything after it is too. In the original the kind most likely comes from a per-type function in another file that LTCG inlined after the constant part of the table had been moved to static data. Here _ReadWriteBarrier in the helper gives every store, but the next property's name is stored too early and two lea move. A const volatile int& parameter bound to a temporary gives the original's order exactly and leaves one stack store. About 40 forms tried. 44 more tables have the same first entry (contrib/families/near/gen_prop.py writes them).

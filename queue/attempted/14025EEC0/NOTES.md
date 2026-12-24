
## 2r-lanes0709-esk (esk), 2026-12-17 02:20:28

Five compiles. Plain std::sqrt gave328 B with impossible negative-sum errno fallback and six saved XMMs. Labelled SSE sqrt model for sum-of-squares removes unreachable negative-domain branch261 B. Explicit positive iteration guard and separate normalized Point264 B; directcosf and natural Normalize(Point) helper inert264. Native271 B conditionally saves XMM6/7 after start/end guard, ours saves both beforecosf; normalized multiplication/add destination and scalar conversion scheduling also differ. Arithmetic/range semantics recovered; no exact claim. No compiler flags changed.

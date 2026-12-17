
## 2r-lanes0709-esk (esk), 2026-12-17 01:48:00

Four compiles: Data-return helper213 B; direct repeated guarded item accesses234 B recovers native repeated unit copies/reloads; explicit zero setter parameter inert234; labelled compiler barrier222 worse, removed. Native setter values loaded R8 before branch while ours deferred inside and placedEAX; native initial first/second pointer copy order also reversed. No claim of actual backup original hierarchy.

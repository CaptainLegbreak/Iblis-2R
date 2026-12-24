Compatibility: tested against the documented original image through the guarded runner; all 105 recovered pages remain excluded.

EQUAL: 156 bytes, with the documented PGO static-guard transformation. A per-class thread-safe static obtains the old value of the shared atomic type counter, then the constructor initializes its type id, vtable, reference counts and members. The canonical counter and GetTypeId pattern come from verified siblings 140F6A8F0/140EF5BA0.

The verified source order (reference-count stores before type-id/vtable assignments) matters even though scheduling puts type-id/vtable stores first in the final machine code. Following assembly order directly used EAX as the zero register and differed after PGO; the actual source order uses ECX and matches. Free-function/constructor form and a named zero were also checked. A read-only normalization of our own object clarified the post-PGO body; no image reads, compilation bypass, or normalizer edits were used.

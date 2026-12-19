Compatibility: tested against the documented original image through the guarded runner; all 105 recovered pages remain excluded.

EQUAL: 156 bytes. Resizes a four-byte array, using exact capacity when empty and otherwise growing by count + 8 + count/2 with overflow rejection. New elements are value-constructed from a local zero; the count is updated only after success. The signed 32-bit tail difference follows the original computation.

The standard placement-new header let MSVC replace initialization with memset (148 bytes). The ordinary inline placement-new definition restores the observed null-guarded construction loop. A named zero value, rather than value initialization at each iteration, places XOR EAX before the loop and gives the exact body. Explicit guarded assignment also matched; a generic fill helper was 154 bytes. The retained source uses actual element construction and the canonical reserve function.

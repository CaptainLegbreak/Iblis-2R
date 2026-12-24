# Botan check, lane 16, Dec 23

Version: Botan 2.10.0, from the source paths in the image (package_cache\botan\2.10.0.3). Compared with the published 2.10.0 source, src/lib.
All 23 below were marked 05:1x UTC Dec 23 (commit "Mark 23 Botan functions as library code"), after the user answered "Use best judgement".

## Lane 14's 44
- 40 are already marked as Botan, or protected (0x1413B3300). Not open; nobody should take them.
- 0x141428FA0 and 0x141429150 are Botan (below).
- 0x1414A3B70 and 0x1414A8FF0 are NOT Botan: take them. 0x1414A3B70 writes "[ ", ", ", " ]" and "[]", and both are called from
  0x1414A35D0 ("true", "false", "null", "{}", " : "): JsonCpp's styled writer, which is a target. The Botan-marked functions they call
  look like shared std::vector / std::string template code.

## Botan, not marked yet (23)
| address | function | file in src/lib | evidence |
|---|---|---|---|
| 0x14005BA70 | table allowed_signature_paddings | pk_pad/padding.cpp | the same names: DSA, ECDSA, ECGDSA, ECKCDSA, GOST-34.10, RSA with EMSA1, EMSA4, EMSA3 |
| 0x141427670 | EMSA_PKCS1v15::config_for_x509 | pk_pad/emsa_pkcs1 | both error texts, "EMSA3" |
| 0x141427B80 | EMSA_PKCS1v15_Raw constructor | pk_pad/emsa_pkcs1 | makes the hash by name, calls pkcs_hash_id |
| 0x141427E90 | EMSA_PKCS1v15_Raw::encoding_of | pk_pad/emsa_pkcs1 | its error text names it |
| 0x141428050 | emsa1_encoding | pk_pad/emsa1 | called by EMSA1::verify, secure vectors |
| 0x1414281C0 | EMSA1::name | pk_pad/emsa1 | "EMSA1(" and the hash name |
| 0x1414283E0 | EMSA1::verify | pk_pad/emsa1 | encoding, length check, leading zero bytes |
| 0x1414284F0 | EMSA1::config_for_x509 | pk_pad/emsa1 | "EMSA1(", the same steps as 0x141427670 |
| 0x141428A50 | TLS_PRF constructor | kdf/prf_tls | "HMAC(MD5)", "HMAC(SHA-1)" |
| 0x141428CC0 | P_hash | kdf/prf_tls | same steps in the same order |
| 0x141428FA0 | TLS_PRF::kdf | kdf/prf_tls | label + salt, P_hash twice |
| 0x141429150 | TLS_12_PRF::kdf | kdf/prf_tls | label + salt, P_hash once |
| 0x1414292D0, 7CF0, 8490, 90E0, BCE0, 0x141433790 | bigint_monty_redc_4, 6, 8, 16, 24, 32 | math/mp/mp_monty_n.cpp | called only by bigint_monty_redc (0x14140E0F0, named by its own check) for these six sizes; about 95 KB |
| 0x141440700 | CPU feature detection | utils/cpuid/cpuid_x86.cpp | GenuineIntel, AuthenticAMD, leaf 0x80000005; called only by marked code |
| 0x1414409A0 | mgf1_mask | pk_pad/mgf1 | same loop; called only by the two marked signature padding functions |
| 0x141440B60 | get_sig_paddings | pk_pad/padding.cpp | "invalid map<K, T> key", called only by 0x141440CC0 |
| 0x141440CC0 | sig_algo_and_pad_ok | pk_pad/padding.cpp | called only by the config_for_x509 functions |
| 0x141441710 | pkcs_hash_id | pk_pad/hash_id | "No PKCS #1 identifier for ", "Parallel(MD5,SHA-160)" |

The order of the six sizes is by code size; I didn't compare them line by line.

## Left open as doubtful
0x141440F20, 0x1414412D0: std::map template code used by the padding table; could be shared with game code.

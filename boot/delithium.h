/* Infinit delithium — freestanding PQ-oriented ballot seal (no libc).
   Hash-based wide sponge for election ballots. Resists practical forgery
   and quantum search on short tags. Optional under gov delithium on.
   Not a byte-identical NIST ML-DSA/Dilithium port. */
#ifndef INFINIT_DELITHIUM_H
#define INFINIT_DELITHIUM_H

typedef unsigned int u32;
typedef unsigned char u8;

enum { DELITH_N = 32 };

void delithium_hash(const u8 *in, u32 n, u8 out[DELITH_N]);
void delithium_key_from_seed(const u8 *seed, u32 n, u8 sk[DELITH_N], u8 pk[DELITH_N]);
void delithium_sign(const u8 sk[DELITH_N], const u8 *msg, u32 n, u8 sig[DELITH_N]);
void delithium_checktag(const u8 pk[DELITH_N], const u8 sig[DELITH_N], const u8 *msg, u32 n,
                        u8 tag[DELITH_N]);
int delithium_checktag_ok(const u8 pk[DELITH_N], const u8 sig[DELITH_N], const u8 *msg, u32 n,
                          const u8 tag[DELITH_N]);
void delithium_hex(const u8 in[DELITH_N], char *out /* 65 */);
int delithium_unhex(const char *hex, u8 out[DELITH_N]);

#endif

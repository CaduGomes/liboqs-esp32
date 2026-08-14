/**
 * oqsconfig.h
 * Configuration for liboqs on ESP32
 */

#define OQS_VERSION_TEXT "0.15.0"
#define OQS_VERSION_MAJOR 0
#define OQS_VERSION_MINOR 15
#define OQS_VERSION_PATCH 0

#define OQS_COMPILE_BUILD_TARGET "ESP32"
#define OQS_DIST_BUILD 1

// Architecture: Generic C (ESP32 is Xtensa/RISC-V, not x86/ARM with NEON/AVX in this context usually)
// We assume no special instructions are available to avoid compilation errors
// #define OQS_USE_OPENSSL 1 // Disable OpenSSL to use internal C implementations

// Algorithms

// ML-DSA (NIST FIPS 204 / Dilithium) — 3 níveis de segurança
#define OQS_ENABLE_SIG_ML_DSA 1
#define OQS_ENABLE_SIG_ml_dsa_44 1
#define OQS_ENABLE_SIG_ml_dsa_65 1
#define OQS_ENABLE_SIG_ml_dsa_87 1

// FALCON (NIST FIPS 206) — 4 variantes (512/1024 + padded)
#define OQS_ENABLE_SIG_FALCON 1
#define OQS_ENABLE_SIG_falcon_512 1
#define OQS_ENABLE_SIG_falcon_1024 1
#define OQS_ENABLE_SIG_falcon_padded_512 1
#define OQS_ENABLE_SIG_falcon_padded_1024 1

// SPHINCS+ SHA2 — 6 variantes (128/192/256-bit × fast/small)
#define OQS_ENABLE_SIG_SPHINCS 1
#define OQS_ENABLE_SIG_sphincs_sha2_128f_simple 1
#define OQS_ENABLE_SIG_sphincs_sha2_128s_simple 1
#define OQS_ENABLE_SIG_sphincs_sha2_192f_simple 1
#define OQS_ENABLE_SIG_sphincs_sha2_192s_simple 1
#define OQS_ENABLE_SIG_sphincs_sha2_256f_simple 1
#define OQS_ENABLE_SIG_sphincs_sha2_256s_simple 1

// SPHINCS+ SHAKE — 6 variantes
#define OQS_ENABLE_SIG_sphincs_shake_128f_simple 1
#define OQS_ENABLE_SIG_sphincs_shake_128s_simple 1
#define OQS_ENABLE_SIG_sphincs_shake_192f_simple 1
#define OQS_ENABLE_SIG_sphincs_shake_192s_simple 1
#define OQS_ENABLE_SIG_sphincs_shake_256f_simple 1
#define OQS_ENABLE_SIG_sphincs_shake_256s_simple 1

// SLH-DSA SHA2 (NIST FIPS 205) — 6 variantes
#define OQS_ENABLE_SIG_SLH_DSA 1
#define OQS_ENABLE_SIG_slh_dsa_pure_sha2_128f 1
#define OQS_ENABLE_SIG_slh_dsa_pure_sha2_128s 1
#define OQS_ENABLE_SIG_slh_dsa_pure_sha2_192f 1
#define OQS_ENABLE_SIG_slh_dsa_pure_sha2_192s 1
#define OQS_ENABLE_SIG_slh_dsa_pure_sha2_256f 1
#define OQS_ENABLE_SIG_slh_dsa_pure_sha2_256s 1

// SLH-DSA SHAKE (NIST FIPS 205) — 6 variantes
#define OQS_ENABLE_SIG_slh_dsa_pure_shake_128f 1
#define OQS_ENABLE_SIG_slh_dsa_pure_shake_128s 1
#define OQS_ENABLE_SIG_slh_dsa_pure_shake_192f 1
#define OQS_ENABLE_SIG_slh_dsa_pure_shake_192s 1
#define OQS_ENABLE_SIG_slh_dsa_pure_shake_256f 1
#define OQS_ENABLE_SIG_slh_dsa_pure_shake_256s 1

// KEMs (Disable all to save space)
// #define OQS_ENABLE_KEM_KYBER 1
// #define OQS_ENABLE_KEM_kyber_512 1

// Randomness and Common
// Use internal implementations
// #define OQS_USE_SHA2_OPENSSL 1 
// #define OQS_USE_SHA3_OPENSSL 1

// We need to ensure we don't try to use instructions not present
#undef OQS_USE_AVX_INSTRUCTIONS
#undef OQS_USE_AVX2_INSTRUCTIONS
#undef OQS_USE_AVX512_INSTRUCTIONS
#undef OQS_USE_AES_INSTRUCTIONS
#undef OQS_USE_BMI1_INSTRUCTIONS
#undef OQS_USE_BMI2_INSTRUCTIONS
#undef OQS_USE_PCLMULQDQ_INSTRUCTIONS
#undef OQS_USE_VPCLMULQDQ_INSTRUCTIONS
#undef OQS_USE_POPCNT_INSTRUCTIONS
#undef OQS_USE_SSE_INSTRUCTIONS
#undef OQS_USE_SSE2_INSTRUCTIONS
#undef OQS_USE_SSE3_INSTRUCTIONS
#undef OQS_USE_ARM_AES_INSTRUCTIONS
#undef OQS_USE_ARM_SHA2_INSTRUCTIONS
#undef OQS_USE_ARM_SHA3_INSTRUCTIONS
#undef OQS_USE_ARM_NEON_INSTRUCTIONS


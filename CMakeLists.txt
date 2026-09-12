idf_build_get_property(target IDF_TARGET)

set(srcs "")

# Common
file(GLOB_RECURSE common_srcs "src/common/*.c")
list(APPEND srcs ${common_srcs})

# SIG sources
# SPHINCS+
file(GLOB_RECURSE sphincs_srcs "src/sig/sphincs/*.c")
list(APPEND srcs ${sphincs_srcs})

# ML-DSA
file(GLOB_RECURSE mldsa_srcs "src/sig/ml_dsa/*.c")
list(APPEND srcs ${mldsa_srcs})

# FALCON
file(GLOB_RECURSE falcon_srcs "src/sig/falcon/*.c")
list(APPEND srcs ${falcon_srcs})

# SLH-DSA
file(GLOB_RECURSE slhdsa_srcs "src/sig/slh_dsa/*.c")
list(APPEND srcs ${slhdsa_srcs})

# ============================================================
# 3ª RODADA NIST — multivariadas (MAYO / SNOVA / UOV)
# Fontes listadas EXPLICITAMENTE (não GLOB): só as variantes habilitadas em
# oqsconfig.h entram no build. Cada variante exige flags próprias (abaixo);
# os símbolos são namespaced pela variante, então convivem no mesmo binário.
# Os wrappers sig_*.c só declaram os símbolos como extern → não precisam dos
# include dirs das variantes (os .c de cada pasta acham seus headers por
# proximidade, regra do #include "" do GCC).
# ============================================================
set(mayo_variants  "")
set(snova_variants "")
if(DEFINED ENV{PQC_EXPLORE})
set(mayo_variants  "mayo-1;mayo-2")
foreach(v ${mayo_variants})
    string(REPLACE "-" "_" v_us ${v})
    list(APPEND srcs "src/sig/mayo/sig_${v_us}.c")
    foreach(f api arithmetic mayo params)
        list(APPEND srcs "src/sig/mayo/pqmayo_${v}_opt/${f}.c")
    endforeach()
endforeach()

set(snova_variants "SNOVA_24_5_4;SNOVA_25_8_3")
foreach(v ${snova_variants})
    list(APPEND srcs "src/sig/snova/sig_snova_${v}.c")
    foreach(f oqs_snova snova snova_aes snova_common snova_shake)
        list(APPEND srcs "src/sig/snova/snova_${v}_opt/${f}.c")
    endforeach()
endforeach()

list(APPEND srcs "src/sig/uov/sig_uov_ov_Ip_pkc_skc.c")
foreach(f blas_matrix blas_matrix_ref ov ov_keypair ov_keypair_computation
         ov_publicmap parallel_matrix_op sign utils_hash utils_prng utils_randombytes)
    list(APPEND srcs "src/sig/uov/pqov_ov_Ip_pkc_skc_ref/${f}.c")
endforeach()
endif()  # PQC_EXPLORE

# Main sig/kem/stfl wrappers
list(APPEND srcs "src/sig/sig.c")
list(APPEND srcs "src/sig_stfl/sig_stfl.c")
list(APPEND srcs "src/kem/kem.c")

# Exclude architecture specific files
list(FILTER srcs EXCLUDE REGEX ".*_avx.*")
list(FILTER srcs EXCLUDE REGEX ".*_sse.*")
list(FILTER srcs EXCLUDE REGEX ".*_neon.*")
list(FILTER srcs EXCLUDE REGEX ".*_arm.*")
list(FILTER srcs EXCLUDE REGEX ".*_aarch64.*")
list(FILTER srcs EXCLUDE REGEX ".*_aes_ni\\.c$")
list(FILTER srcs EXCLUDE REGEX ".*_ni\\.c$")
list(FILTER srcs EXCLUDE REGEX ".*_x86_.*")
list(FILTER srcs EXCLUDE REGEX ".*_ossl.*")

# Exclude problematic SIMD files for Keccak/SHA3 explicitly if they slip through
list(FILTER srcs EXCLUDE REGEX ".*SIMD256\\.c$")
list(FILTER srcs EXCLUDE REGEX ".*SIMD512\\.c$")

# Setup include directory structure
set(OQS_INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/include/oqs")

# Helper macro to copy header
macro(copy_header src_path)
    file(COPY "${CMAKE_CURRENT_LIST_DIR}/${src_path}" DESTINATION "${OQS_INCLUDE_DIR}")
endmacro()

# Copy headers
copy_header("src/oqs.h")
copy_header("src/common/common.h")
copy_header("src/common/rand/rand.h")
copy_header("src/common/rand/rand_nist.h")
copy_header("src/common/aes/aes.h")
copy_header("src/common/aes/aes_ops.h")
copy_header("src/common/sha2/sha2.h")
copy_header("src/common/sha2/sha2_ops.h")
copy_header("src/common/sha3/sha3.h")
copy_header("src/common/sha3/sha3_ops.h")
copy_header("src/common/sha3/sha3x4.h")
copy_header("src/common/sha3/sha3x4_ops.h")

copy_header("src/sig/sig.h")
copy_header("src/sig/sphincs/sig_sphincs.h")
copy_header("src/sig/ml_dsa/sig_ml_dsa.h")
copy_header("src/sig/falcon/sig_falcon.h")
copy_header("src/sig/slh_dsa/sig_slh_dsa.h")
copy_header("src/sig/mayo/sig_mayo.h")
copy_header("src/sig/snova/sig_snova.h")
copy_header("src/sig/uov/sig_uov.h")
copy_header("src/sig_stfl/sig_stfl.h")

copy_header("src/kem/kem.h")

# Include directories for component
set(INCLUDE_DIRS
    "include"
    "src/common"
    "src/common/pqclean_shims"  # Needed for sha2.h, compat.h, etc. used by PQClean implementations
    "src"
    "src/sig/sphincs"
    "src/sig/sphincs/pqclean_sphincs-sha2-128f-simple_clean"
    "src/sig/sphincs/pqclean_sphincs-sha2-128s-simple_clean"
    "src/common/sha3/xkcp_low/KeccakP-1600/plain-64bits"
    "src/common/sha3/xkcp_low/KeccakP-1600times4/serial"
    "src/common/sha3/xkcp_low/KeccakP-1600/avx2" # Include only for header search, problematic C files excluded by filter
)

# Register component
idf_component_register(SRCS ${srcs}
                       INCLUDE_DIRS ${INCLUDE_DIRS}
                       REQUIRES mbedtls esp_timer)

target_compile_definitions(${COMPONENT_LIB} PRIVATE "-DOQS_NO_OPENSSL")

# Each ml_dsa ref directory shares the same config.h but requires a different
# DILITHIUM_MODE to produce correctly namespaced symbols (44→2, 65→3, 87→5).
file(GLOB mldsa_44_ref_srcs "src/sig/ml_dsa/pqcrystals-dilithium-standard_ml-dsa-44_ref/*.c")
file(GLOB mldsa_65_ref_srcs "src/sig/ml_dsa/pqcrystals-dilithium-standard_ml-dsa-65_ref/*.c")
file(GLOB mldsa_87_ref_srcs "src/sig/ml_dsa/pqcrystals-dilithium-standard_ml-dsa-87_ref/*.c")

set_source_files_properties(${mldsa_44_ref_srcs} PROPERTIES COMPILE_FLAGS "-DDILITHIUM_MODE=2")
set_source_files_properties(${mldsa_65_ref_srcs} PROPERTIES COMPILE_FLAGS "-DDILITHIUM_MODE=3")
set_source_files_properties(${mldsa_87_ref_srcs} PROPERTIES COMPILE_FLAGS "-DDILITHIUM_MODE=5")


# ── Flags por variante das multivariadas ───────────────────────────────────
# Cada pasta compartilha os mesmos nomes de arquivo mas parametriza o esquema
# por macro; sem isto os símbolos saem errados/duplicados.
# MAYO-2 é o único SEM -DHAVE_STACKEFFICIENT (upstream) → usa mais stack.
set(MAYO_FLAGS_mayo-1 "-DMAYO_VARIANT=MAYO_1 -DMAYO_BUILD_TYPE_OPT -DHAVE_RANDOMBYTES_NORETVAL -DHAVE_STACKEFFICIENT")
set(MAYO_FLAGS_mayo-2 "-DMAYO_VARIANT=MAYO_2 -DMAYO_BUILD_TYPE_OPT -DHAVE_RANDOMBYTES_NORETVAL")
set(MAYO_FLAGS_mayo-3 "-DMAYO_VARIANT=MAYO_3 -DMAYO_BUILD_TYPE_OPT -DHAVE_RANDOMBYTES_NORETVAL -DHAVE_STACKEFFICIENT")
set(MAYO_FLAGS_mayo-5 "-DMAYO_VARIANT=MAYO_5 -DMAYO_BUILD_TYPE_OPT -DHAVE_RANDOMBYTES_NORETVAL -DHAVE_STACKEFFICIENT")
foreach(v ${mayo_variants})
    file(GLOB _v_srcs "${CMAKE_CURRENT_LIST_DIR}/src/sig/mayo/pqmayo_${v}_opt/*.c")
    set_source_files_properties(${_v_srcs} PROPERTIES
        COMPILE_FLAGS "${MAYO_FLAGS_${v}}"
        INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/src/sig/mayo/pqmayo_${v}_opt")
endforeach()

set(SNOVA_FLAGS_SNOVA_24_5_4 "-DOPTIMISATION=1 -Dv_SNOVA=24 -Do_SNOVA=5 -Dl_SNOVA=4 -Dsk_is_seed=1 -DPK_EXPAND_SHAKE=0 -DSNOVA_LIBOQS")
set(SNOVA_FLAGS_SNOVA_25_8_3 "-DOPTIMISATION=1 -Dv_SNOVA=25 -Do_SNOVA=8 -Dl_SNOVA=3 -Dsk_is_seed=1 -DPK_EXPAND_SHAKE=0 -DSNOVA_LIBOQS")
foreach(v ${snova_variants})
    file(GLOB _v_srcs "${CMAKE_CURRENT_LIST_DIR}/src/sig/snova/snova_${v}_opt/*.c")
    set_source_files_properties(${_v_srcs} PROPERTIES
        COMPILE_FLAGS "${SNOVA_FLAGS_${v}}"
        INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/src/sig/snova/snova_${v}_opt")
endforeach()

file(GLOB _uov_srcs "${CMAKE_CURRENT_LIST_DIR}/src/sig/uov/pqov_ov_Ip_pkc_skc_ref/*.c")
# (inofensivo quando PQC_EXPLORE está off: os arquivos não estão em ${srcs})
set_source_files_properties(${_uov_srcs} PROPERTIES
    # _MALLOC_: sk_t (237.896 B) e pk_t (278 KB) vão para o HEAP em vez da
    # stack — sem isto, ov_expand_and_sign/verify estouram qualquer stack do C6.
    # _SAVE_MEMORY_ NÃO pode ser usado: ov_publicmap_pkc() é declarado em ov.h
    # mas não tem definição nesta variante do liboqs (erro de link).
    # Consequência: UOV precisa de ~278 KB de HEAP no pico, o que é
    # INCOMPATÍVEL com a stack de 320 KB que o MAYO exige. Por isso UOV tem
    # perfil de build próprio (make pqc-explore-uov / sdkconfig.explore-uov).
    COMPILE_FLAGS "-D_OV256_112_44 -D_OV_PKC_SKC -D_UTILS_OQS_ -D_MALLOC_"
    INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/src/sig/uov/pqov_ov_Ip_pkc_skc_ref")

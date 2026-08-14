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

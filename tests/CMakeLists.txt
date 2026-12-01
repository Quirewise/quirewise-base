function(qw_base_test name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE Quirewise::Base)
    target_compile_features(${name} PRIVATE c_std_11)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

qw_base_test(quirewise_runtime_abi runtime_abi_test.c)
qw_base_test(compression_vectors test_compression.c)
qw_base_test(compression_7z_vectors test_seven_zip.c)
qw_base_test(compression_xz_vectors test_xz.c)
qw_base_test(quirewise_compression_fuzz_smoke compression_fuzz_smoke.c)
qw_base_test(quirewise_crypto_tests test_crypto.c)
qw_base_test(charset_vectors test_charset.c)
qw_base_test(quirewise_png_test test_png.c)
qw_base_test(quirewise_png_decode_test png_decode_test.c)
qw_base_test(quirewise_jpeg_test jpeg_test.c)
qw_base_test(quirewise_bzip2_test bzip2_test.c)

add_executable(quirewise_ccitt_test ccitt_test.c)
target_link_libraries(quirewise_ccitt_test PRIVATE Quirewise::Base)
target_compile_features(quirewise_ccitt_test PRIVATE c_std_11)
target_compile_definitions(quirewise_ccitt_test PRIVATE
    QW_CCITT_G4_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/data/ccitt/scan.g4"
    QW_CCITT_PBM_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/data/ccitt/scan.pbm")
add_test(NAME quirewise_ccitt COMMAND quirewise_ccitt_test)

add_executable(quirewise_jbig2_test jbig2_test.c)
target_link_libraries(quirewise_jbig2_test PRIVATE Quirewise::Base)
target_compile_features(quirewise_jbig2_test PRIVATE c_std_11)
target_compile_definitions(quirewise_jbig2_test PRIVATE
    QW_JBIG2_SYMBOL_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/data/jbig2/symbol-dict.jb2"
    QW_JBIG2_SYMBOL_PBM="${CMAKE_CURRENT_SOURCE_DIR}/data/jbig2/symbol-dict.pbm"
    QW_JBIG2_FILEHEADER_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/data/jbig2/file-header.jb2"
    QW_JBIG2_FILEHEADER_PBM="${CMAKE_CURRENT_SOURCE_DIR}/data/jbig2/file-header.pbm"
    QW_JBIG2_BENCH_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/jbig2")
add_test(NAME quirewise_jbig2_test COMMAND quirewise_jbig2_test)
# JPEG 2000 unit tests (the decoder lives in the base package).
function(qw_base_jp2_test name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE Quirewise::Base)
    target_compile_features(${name} PRIVATE c_std_11)
    target_include_directories(${name} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../src/v03/jp2")
    add_test(NAME ${name} COMMAND ${name})
endfunction()

qw_base_jp2_test(quirewise_jp2_packet_header_test jp2_packet_header_test.c)
qw_base_jp2_test(quirewise_jp2_packed_headers_test jp2_packed_headers_test.c)
qw_base_jp2_test(quirewise_jp2_packet_body_test jp2_packet_body_test.c)
qw_base_jp2_test(quirewise_jp2_packet_progression_test jp2_packet_progression_test.c)
qw_base_jp2_test(quirewise_jp2_tier1_decoder_test jp2_tier1_decoder_test.c)
qw_base_jp2_test(quirewise_jp2_tier1_model_test jp2_tier1_model_test.c)
qw_base_jp2_test(quirewise_jp2_dwt_test jp2_dwt_test.c)
qw_base_jp2_test(quirewise_jp2_mq_test jp2_mq_test.c)

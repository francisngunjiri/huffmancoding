#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int original_bits;
    int compressed_bits;
    double compression_ratio;
    int distinct_chars;
    int total_tokens;
} HuffmanMetrics;

typedef enum {
    ALGORITHM_HUFFMAN,
    ALGORITHM_ZIP_GZIP,
    ALGORITHM_DEFLATE,
    ALGORITHM_BROTLI,
    ALGORITHM_LZ77,
    ALGORITHM_JPEG,
    ALGORITHM_PNG,
    ALGORITHM_MP3,
    ALGORITHM_MPEG,
    ALGORITHM_HPACK,
    ALGORITHM_DATABASE,
    ALGORITHM_DNA
} CompressionAlgorithm;

HuffmanMetrics analyze_huffman(const char* text);
HuffmanMetrics analyze_algorithm(const char* text, CompressionAlgorithm algo);

#ifdef __cplusplus
}
#endif

#endif
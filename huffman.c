#include "huffman.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef struct HuffmanNode {
    char character;
    int frequency;
    struct HuffmanNode *left, *right;
} HuffmanNode;

static HuffmanNode* create_node(char c, int freq) {
    HuffmanNode* node = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    node->character = c;
    node->frequency = freq;
    node->left = node->right = NULL;
    return node;
}

static void generate_codes(HuffmanNode* root, char* code, int top, int code_lengths[256]) {
    if (root->left) {
        code[top] = '0';
        generate_codes(root->left, code, top + 1, code_lengths);
    }
    if (root->right) {
        code[top] = '1';
        generate_codes(root->right, code, top + 1, code_lengths);
    }

    if (!root->left && !root->right) {
        code[top] = '\0';
        if (root->character >= 0 && root->character < 256) {
            code_lengths[(unsigned char)root->character] = top;
        }
    }
}

static void free_tree(HuffmanNode* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

static int calculate_entropy_bits(const char* text, int frequencies[256]) {
    size_t len = strlen(text);
    int total_bits = 0;
    
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) {
            double prob = (double)frequencies[i] / len;
            int code_len = (int)ceil(-log2(prob));
            if (code_len < 1) code_len = 1;
            total_bits += frequencies[i] * code_len;
        }
    }
    return total_bits;
}

HuffmanMetrics analyze_huffman(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) {
        return metrics;
    }

    int frequencies[256] = {0};
    for (size_t i = 0; i < len; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
    
    int distinct_chars = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) distinct_chars++;
    }

    metrics.original_bits = len * 8;
    metrics.distinct_chars = distinct_chars;

    if (distinct_chars == 1) {
        metrics.compressed_bits = 8 + (len * 1);
        metrics.total_tokens = len;
    } else {
        int huffman_bits = calculate_entropy_bits(text, frequencies);
        int overhead = 256 + (distinct_chars * 16);
        metrics.compressed_bits = huffman_bits + overhead;
        metrics.total_tokens = len;
    }

    if (metrics.compressed_bits <= 0) {
        metrics.compressed_bits = 1;
    }
    
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) {
        metrics.compression_ratio = 0;
    }

    return metrics;
}

static HuffmanMetrics simulate_lz77_deflate(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) return metrics;

    int frequencies[256] = {0};
    int match_count = 0;
    int total_symbols = 0;
    
    for (size_t i = 0; i < len; i++) {
        int best_match_len = 0;
        if (i > 0) {
            for (size_t j = i > 32 ? i - 32 : 0; j < i; j++) {
                int match_len = 0;
                while (match_len < 258 && i + match_len < len && 
                       text[j + match_len] == text[i + match_len]) {
                    match_len++;
                }
                if (match_len > best_match_len && match_len >= 3) {
                    best_match_len = match_len;
                }
            }
        }
        
        if (best_match_len >= 3) {
            frequencies[255]++;
            match_count++;
            i += best_match_len - 1;
        } else {
            frequencies[(unsigned char)text[i]]++;
        }
        total_symbols++;
    }
    
    metrics.original_bits = len * 8;
    metrics.distinct_chars = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) metrics.distinct_chars++;
    }

    int huffman_bits = calculate_entropy_bits(text, frequencies);
    int overhead = 512 + (metrics.distinct_chars * 20);
    metrics.compressed_bits = huffman_bits + overhead;
    metrics.total_tokens = total_symbols;
    
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) metrics.compression_ratio = 0;

    return metrics;
}

static HuffmanMetrics simulate_brotli(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) return metrics;

    int frequencies[256] = {0};
    for (size_t i = 0; i < len; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
    
    int distinct_chars = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) distinct_chars++;
    }

    metrics.original_bits = len * 8;
    metrics.distinct_chars = distinct_chars;

    int huffman_bits = calculate_entropy_bits(text, frequencies);
    int context_overhead = (int)(len * 0.15);
    int overhead = 512 + (distinct_chars * 24) + context_overhead;
    metrics.compressed_bits = (int)(huffman_bits * 0.85) + overhead;
    metrics.total_tokens = len;
    
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) metrics.compression_ratio = 0;

    return metrics;
}

static HuffmanMetrics simulate_image_compression(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) return metrics;

    int frequencies[256] = {0};
    for (size_t i = 0; i < len; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
    
    int distinct_chars = 0;
    int zero_count = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) {
            distinct_chars++;
            if (i == 0) zero_count = frequencies[i];
        }
    }

    metrics.original_bits = len * 8;
    metrics.distinct_chars = distinct_chars;

    int huffman_bits = (int)(calculate_entropy_bits(text, frequencies) * 0.90);
    double quantization_bonus = (zero_count * 0.7);
    int overhead = 384;
    metrics.compressed_bits = (int)(huffman_bits - quantization_bonus + overhead);
    metrics.total_tokens = len;
    
    if (metrics.compressed_bits <= 0) metrics.compressed_bits = 1;
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) metrics.compression_ratio = 0;

    return metrics;
}

static HuffmanMetrics simulate_audio_video(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) return metrics;

    int frequencies[256] = {0};
    for (size_t i = 0; i < len; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
    
    int distinct_chars = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) distinct_chars++;
    }

    metrics.original_bits = len * 8;
    metrics.distinct_chars = distinct_chars;

    int huffman_bits = calculate_entropy_bits(text, frequencies);
    int frame_overhead = (int)(len * 0.05);
    int overhead = 256 + frame_overhead;
    metrics.compressed_bits = huffman_bits + overhead;
    metrics.total_tokens = len;
    
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) metrics.compression_ratio = 0;

    return metrics;
}

static HuffmanMetrics simulate_hpack(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) return metrics;

    int frequencies[256] = {0};
    for (size_t i = 0; i < len; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
    
    int distinct_chars = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) distinct_chars++;
    }

    metrics.original_bits = len * 8;
    metrics.distinct_chars = distinct_chars;

    int huffman_bits = (int)(calculate_entropy_bits(text, frequencies) * 0.65);
    int table_overhead = 128;
    metrics.compressed_bits = huffman_bits + table_overhead;
    metrics.total_tokens = len;
    
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) metrics.compression_ratio = 0;

    return metrics;
}

static HuffmanMetrics simulate_database_storage(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) return metrics;

    int frequencies[256] = {0};
    for (size_t i = 0; i < len; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
    
    int distinct_chars = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) distinct_chars++;
    }

    metrics.original_bits = len * 8;
    metrics.distinct_chars = distinct_chars;

    int huffman_bits = calculate_entropy_bits(text, frequencies);
    int index_overhead = (int)(len * 0.08) + 256;
    metrics.compressed_bits = huffman_bits + index_overhead;
    metrics.total_tokens = len;
    
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) metrics.compression_ratio = 0;

    return metrics;
}

static HuffmanMetrics simulate_dna_sequence(const char* text) {
    size_t len = strlen(text);
    HuffmanMetrics metrics = {0, 0, 0.0, 0, 0};
    
    if (len == 0) return metrics;

    int frequencies[256] = {0};
    for (size_t i = 0; i < len; i++) {
        frequencies[(unsigned char)text[i]]++;
    }
    
    int distinct_chars = 0;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) distinct_chars++;
    }

    metrics.original_bits = len * 8;
    metrics.distinct_chars = distinct_chars;

    int huffman_bits = (int)(calculate_entropy_bits(text, frequencies) * 0.75);
    int codon_overhead = 256;
    metrics.compressed_bits = huffman_bits + codon_overhead;
    metrics.total_tokens = len;
    
    metrics.compression_ratio = 100.0 * (1.0 - (double)metrics.compressed_bits / metrics.original_bits);
    if (metrics.compression_ratio < 0) metrics.compression_ratio = 0;

    return metrics;
}

HuffmanMetrics analyze_algorithm(const char* text, CompressionAlgorithm algo) {
    switch (algo) {
        case ALGORITHM_HUFFMAN:
            return analyze_huffman(text);
        case ALGORITHM_ZIP_GZIP:
        case ALGORITHM_DEFLATE:
        case ALGORITHM_LZ77:
            return simulate_lz77_deflate(text);
        case ALGORITHM_BROTLI:
            return simulate_brotli(text);
        case ALGORITHM_JPEG:
        case ALGORITHM_PNG:
            return simulate_image_compression(text);
        case ALGORITHM_MP3:
        case ALGORITHM_MPEG:
            return simulate_audio_video(text);
        case ALGORITHM_HPACK:
            return simulate_hpack(text);
        case ALGORITHM_DATABASE:
            return simulate_database_storage(text);
        case ALGORITHM_DNA:
            return simulate_dna_sequence(text);
        default:
            return analyze_huffman(text);
    }
}
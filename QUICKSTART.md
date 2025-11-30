# Quick Start Guide - Huffman Coding Showcase

## 30-Second Setup

```bash
# Clone/navigate to project
cd huffmancoding

# Build
mkdir -p build && cd build
cmake .. && make

# Run
./HuffmanShowcase
```

## First Run

1. **Launch the application** - Window opens with 6 application tabs on the left
2. **Click an application** - e.g., "File Compression"
3. **View algorithms** - Scrollable list of compression methods (ZIP, DEFLATE, BROTLI, etc.)
4. **Enter text** - Type in the "Input Text:" field (default: ABRACADABRA)
5. **Click "Analyze & Compress"** - See real-time compression results
6. **Review metrics:**
   - Original size vs compressed size
   - Compression ratio (%)
   - Bytes saved

## Example: Testing ZIP Compression

```
Input: "ABRACADABRA"

Results:
- Original: 88 bits (11 bytes)
- Compressed: ~45 bits (6 bytes)
- Ratio: ~49% compression
```

## Exploring All Algorithms

| Application | Algorithms | Best For |
|-------------|-----------|----------|
| **File Compression** | ZIP, DEFLATE, BROTLI, LZ77 | General files |
| **Image** | JPEG, PNG | Photos, graphics |
| **Multimedia** | MP3, MPEG | Audio, video |
| **Web** | HTTP/2 HPACK | Web headers |
| **Storage** | Database | Archive systems |
| **Scientific** | DNA | Genomic data |

## Tips

- **Try different inputs:** Repetitive text compresses better
- **Compare algorithms:** Same input, different compression rates
- **Observe patterns:** More distinct characters = less compression
- **Test edge cases:** Single character, empty strings, very long text

## System Requirements

- Linux/Unix system with GTK 4.0
- 232 KB disk space for executable
- 50 MB RAM available

## Troubleshooting

| Issue | Solution |
|-------|----------|
| GTK warnings | Non-critical, ignore safely |
| Slow startup | First GUI render takes 1-2 seconds |
| Can't run | `chmod +x HuffmanShowcase` |

## Files Included

- `HuffmanShowcase` - Main executable
- `libhuffman_engine.a` - Algorithm library
- `../huffman.c/h` - Source code
- `../main.cpp` - GUI source
- `../README.md` - Full documentation

## Next Steps

1. Read **README.md** for detailed information
2. Explore **source code** (well-commented)
3. Modify algorithms and recompile
4. Add your own compression methods
5. Build a real compressor using this as reference

---

**Questions?** See README.md for comprehensive documentation.

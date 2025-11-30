#include <gtkmm.h>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "huffman.h"

class HuffmanAppWindow : public Gtk::ApplicationWindow
{
public:
    HuffmanAppWindow();
    virtual ~HuffmanAppWindow() {}

protected:
    void on_compress_button_clicked();
    void on_tab_page_switch(Gtk::Widget* page, guint page_num);

    Gtk::Box m_main_box;
    Gtk::Notebook m_notebook;
    Gtk::Label m_title_label;

    Gtk::Box m_core_demo_box;
    Gtk::TextView m_input_text_view;
    Gtk::Button m_compress_button;
    Gtk::Label m_results_label;
    
    Gtk::Widget* create_format_page(const Glib::ustring& title, const Glib::ustring& content);
};

HuffmanAppWindow::HuffmanAppWindow()
    : Gtk::ApplicationWindow(),
      m_main_box(Gtk::Orientation::HORIZONTAL, 0),
      m_title_label("Core Demo (The Engine)"),
      m_core_demo_box(Gtk::Orientation::VERTICAL, 10),
      m_compress_button("Analyze & Compress"),
      m_results_label("Enter text and click 'Analyze & Compress' to view the results.")
{
    set_title("Huffman Coding - File Compression Formats");
    set_default_size(1000, 700);

    Gtk::Box* sidebar_box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
    sidebar_box->set_halign(Gtk::Align::START);
    sidebar_box->set_valign(Gtk::Align::FILL);
    
    auto sidebar_style = Gtk::CssProvider::create();
    sidebar_style->load_from_data(".sidebar { background-color: #374151; color: white; padding: 10px; }");
    Gtk::StyleContext::add_provider_for_display(Gdk::Display::get_default(), sidebar_style, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    sidebar_box->add_css_class("sidebar");

    Gtk::Label* header_label = Gtk::make_managed<Gtk::Label>("Huffman Encoding");
    header_label->add_css_class("title-2");
    sidebar_box->append(*header_label);

    m_notebook.set_scrollable(true);
    m_notebook.set_tab_pos(Gtk::PositionType::LEFT);

    m_core_demo_box.set_margin(15);
    m_core_demo_box.set_spacing(10);
    
    auto label1 = Gtk::make_managed<Gtk::Label>("Enter text to analyze Huffman compression:");
    label1->set_halign(Gtk::Align::START);
    m_core_demo_box.append(*label1);
    m_core_demo_box.append(m_input_text_view);
    
    auto buffer = m_input_text_view.get_buffer();
    buffer->set_text("ABRACADABRA");
    m_input_text_view.set_vexpand(true);
    m_input_text_view.set_size_request(-1, 80);

    m_core_demo_box.append(m_compress_button);
    m_core_demo_box.append(*Gtk::make_managed<Gtk::Separator>());
    auto label2 = Gtk::make_managed<Gtk::Label>("Compression Results");
    label2->set_halign(Gtk::Align::START);
    m_core_demo_box.append(*label2);
    m_core_demo_box.append(m_results_label);
    m_results_label.set_halign(Gtk::Align::START);
    m_results_label.set_margin(10);

    auto core_tab = Gtk::make_managed<Gtk::Label>("Core Engine");
    m_notebook.append_page(m_core_demo_box, *core_tab);

    auto tab2 = Gtk::make_managed<Gtk::Label>("ZIP/GZIP Format");
    m_notebook.append_page(*create_format_page("ZIP/GZIP/PKZIP Format", 
        "Huffman coding in ZIP/GZIP/PKZIP works in combination with LZ77 deflation. First, LZ77 replaces repeated byte sequences with (length, distance) tokens. Then Huffman coding compresses these tokens by assigning shorter bit sequences to the most frequent tokens. This two-stage compression achieves high compression ratios for repetitive data."
    ), *tab2);

    auto tab3 = Gtk::make_managed<Gtk::Label>("DEFLATE");
    m_notebook.append_page(*create_format_page("DEFLATE Algorithm", 
        "DEFLATE combines LZ77 and Huffman coding. LZ77 generates a stream of symbols and lengths. Huffman coding is applied to this stream, using separate code trees for literals/lengths and distances. The final output includes the Huffman code trees and the encoded data, allowing decompression without prior knowledge of the data."
    ), *tab3);

    auto tab4 = Gtk::make_managed<Gtk::Label>("BROTLI");
    m_notebook.append_page(*create_format_page("BROTLI Compression", 
        "Brotli extends the DEFLATE approach using context modeling and multiple Huffman code tables. It provides better compression ratios than GZIP by analyzing the statistical context of data and applying different Huffman codes for different contexts. Commonly used in HTTP compression for web transmission."
    ), *tab4);
    
    auto tab5 = Gtk::make_managed<Gtk::Label>("Pipeline");
    m_notebook.append_page(*create_format_page("LZ77 + Huffman Pipeline", 
        "The complete pipeline: raw data is scanned by LZ77 to find repeated patterns. These patterns are encoded as literal bytes or (length, distance) pairs. The resulting symbol stream is analyzed for frequency distribution. Finally, Huffman coding assigns variable-length binary codes to frequent symbols, significantly reducing file size."
    ), *tab5);

    auto tab6 = Gtk::make_managed<Gtk::Label>("Image Compression");
    m_notebook.append_page(*create_format_page("Image Compression (JPEG, PNG)", 
        "Huffman coding is integral to image formats like JPEG and PNG. In JPEG, Huffman coding encodes quantized DCT (Discrete Cosine Transform) coefficients after frequency analysis. PNG uses similar techniques for lossless compression. The high frequency of zero values in quantized data makes Huffman coding particularly effective for reducing file sizes while maintaining visual fidelity."
    ), *tab6);

    auto tab7 = Gtk::make_managed<Gtk::Label>("Multimedia");
    m_notebook.append_page(*create_format_page("Audio and Video Compression (MP3, MPEG)", 
        "Multimedia codecs use Huffman coding to compress spectral and frame data. MP3 applies Huffman encoding to quantized frequency coefficients after psychoacoustic analysis. MPEG video formats compress motion vectors and residual data using Huffman coding. This enables efficient storage and streaming of audio and video content over networks and on storage devices."
    ), *tab7);

    auto tab8 = Gtk::make_managed<Gtk::Label>("Telecommunications");
    m_notebook.append_page(*create_format_page("Data Transmission and Networks", 
        "Huffman coding is widely applied in telecommunications and computer networks to reduce transmitted data volume. This optimization decreases bandwidth requirements, accelerates transfer speeds, and reduces latency. Networks employ Huffman coding in various protocols to compress packet payloads, making efficient use of limited bandwidth resources in both wired and wireless communications."
    ), *tab8);

    auto tab9 = Gtk::make_managed<Gtk::Label>("Fax Machines");
    m_notebook.append_page(*create_format_page("Modified Huffman in Facsimile", 
        "Group 3 facsimile machines use Modified Huffman (MH) coding, a variant optimized for one-dimensional run-length encoding of black and white pixel runs. This technique is highly effective for typical fax content which consists of long runs of identical pixel values. MH coding significantly reduces transmission time and storage requirements for fax documents."
    ), *tab9);

    auto tab10 = Gtk::make_managed<Gtk::Label>("HTTP/2");
    m_notebook.append_page(*create_format_page("HTTP/2 Header Compression (HPACK)", 
        "The HPACK compression technique in HTTP/2 uses a predefined Huffman code table to compress HTTP headers. Headers contain repetitive fields like User-Agent and Accept-Language. Huffman coding reduces header size by 50-80%, improving web performance, reducing latency, and decreasing bandwidth consumption for web browsers and servers."
    ), *tab10);

    auto tab11 = Gtk::make_managed<Gtk::Label>("Data Storage");
    m_notebook.append_page(*create_format_page("Database and Archive Systems", 
        "Huffman coding is used in databases and archiving systems to compress stored data. This reduces disk space requirements, lowering storage costs and potentially improving data retrieval speeds through reduced I/O operations. Many modern database systems incorporate Huffman coding as part of their compression pipelines for both active and archived data."
    ), *tab11);

    auto tab12 = Gtk::make_managed<Gtk::Label>("Specialized");
    m_notebook.append_page(*create_format_page("Specialized Scientific Applications", 
        "Huffman coding finds applications in specialized fields including DNA sequence analysis for managing large genomic datasets, wireless sensor networks where data must be compressed before transmission due to energy constraints, and scientific computing where massive datasets require efficient compression. These applications benefit from Huffman's optimal compression properties for their specific data distributions."
    ), *tab12);

    m_compress_button.signal_clicked().connect(sigc::mem_fun(*this, &HuffmanAppWindow::on_compress_button_clicked));

    m_main_box.append(*sidebar_box);
    m_main_box.append(m_notebook);
    
    m_notebook.set_vexpand(true);
    m_notebook.set_hexpand(true);
    
    set_child(m_main_box);
}

Gtk::Widget* HuffmanAppWindow::create_format_page(const Glib::ustring& title, const Glib::ustring& content)
{
    Gtk::Box* box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
    box->set_margin(15);
    
    Gtk::Label* title_label = Gtk::make_managed<Gtk::Label>(title, Gtk::Align::START);
    title_label->add_css_class("title-3");
    box->append(*title_label);
    
    Gtk::Label* content_label = Gtk::make_managed<Gtk::Label>(content, Gtk::Align::START);
    content_label->set_wrap(true);
    content_label->set_margin(10);
    
    Gtk::Frame* frame = Gtk::make_managed<Gtk::Frame>();
    frame->set_label("Description");
    frame->set_margin(10);
    frame->set_child(*content_label);
    
    box->append(*frame);
    return box;
}


void HuffmanAppWindow::on_compress_button_clicked()
{
    auto buffer = m_input_text_view.get_buffer();
    Glib::ustring input_text = buffer->get_text().uppercase().c_str();

    HuffmanMetrics metrics = analyze_huffman(input_text.c_str());

    std::stringstream ss;
    ss << "Analysis Results\n";
    ss << "================\n\n";
    ss << "Input Text: " << input_text << "\n";
    ss << "Text Length: " << input_text.length() << " characters\n";
    ss << "Distinct Characters: " << metrics.distinct_chars << "\n\n";
    ss << "Original Size (8-bit ASCII): " << metrics.original_bits << " bits";
    ss << " (" << (metrics.original_bits / 8) << " bytes)\n";
    ss << "Compressed Size (Huffman): " << metrics.compressed_bits << " bits";
    ss << " (" << ((metrics.compressed_bits + 7) / 8) << " bytes)\n";
    ss << "Compression Ratio: " << std::fixed << std::setprecision(2) << metrics.compression_ratio << "%\n";
    ss << "Saved: " << (metrics.original_bits - metrics.compressed_bits) << " bits";
    ss << " (" << ((metrics.original_bits - metrics.compressed_bits) / 8) << " bytes)";

    m_results_label.set_text(ss.str());
}

int main(int argc, char* argv[])
{
    auto app = Gtk::Application::create("org.huffman.compression");
    
    return app->make_window_and_run<HuffmanAppWindow>(argc, argv);
}
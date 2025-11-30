#include <gtkmm.h>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <map>
#include "huffman.h"

class AlgorithmPanel : public Gtk::Box
{
public:
    AlgorithmPanel(const Glib::ustring& title, CompressionAlgorithm algo);
    virtual ~AlgorithmPanel() {}

private:
    void on_compress_clicked();

    CompressionAlgorithm m_algorithm;
    Gtk::TextView* m_input_view;
    Gtk::Label* m_results_label;
};

AlgorithmPanel::AlgorithmPanel(const Glib::ustring& title, CompressionAlgorithm algo)
    : Gtk::Box(Gtk::Orientation::VERTICAL, 10),
      m_algorithm(algo)
{
    set_margin(15);
    set_spacing(10);

    auto title_label = Gtk::make_managed<Gtk::Label>(title);
    title_label->add_css_class("title-4");
    title_label->set_halign(Gtk::Align::START);
    append(*title_label);

    auto input_label = Gtk::make_managed<Gtk::Label>("Input Text:");
    input_label->set_halign(Gtk::Align::START);
    append(*input_label);

    m_input_view = Gtk::make_managed<Gtk::TextView>();
    auto buffer = m_input_view->get_buffer();
    buffer->set_text("ABRACADABRA");
    m_input_view->set_vexpand(true);
    m_input_view->set_size_request(-1, 60);
    append(*m_input_view);

    auto compress_button = Gtk::make_managed<Gtk::Button>("Analyze & Compress");
    compress_button->signal_clicked().connect(sigc::mem_fun(*this, &AlgorithmPanel::on_compress_clicked));
    append(*compress_button);

    auto sep = Gtk::make_managed<Gtk::Separator>();
    append(*sep);

    auto result_label = Gtk::make_managed<Gtk::Label>("Results:");
    result_label->set_halign(Gtk::Align::START);
    append(*result_label);

    m_results_label = Gtk::make_managed<Gtk::Label>("Enter text and click 'Analyze & Compress'");
    m_results_label->set_halign(Gtk::Align::START);
    m_results_label->set_margin(10);
    m_results_label->set_wrap(true);
    append(*m_results_label);
}

void AlgorithmPanel::on_compress_clicked()
{
    auto buffer = m_input_view->get_buffer();
    Glib::ustring input_text = buffer->get_text().uppercase().c_str();

    HuffmanMetrics metrics = analyze_algorithm(input_text.c_str(), m_algorithm);

    std::stringstream ss;
    ss << "Analysis Results\n";
    ss << "================\n\n";
    ss << "Input Text: " << input_text << "\n";
    ss << "Text Length: " << input_text.length() << " characters\n";
    ss << "Distinct Characters: " << metrics.distinct_chars << "\n\n";
    ss << "Original Size (8-bit ASCII): " << metrics.original_bits << " bits";
    ss << " (" << (metrics.original_bits / 8) << " bytes)\n";
    ss << "Compressed Size: " << metrics.compressed_bits << " bits";
    ss << " (" << ((metrics.compressed_bits + 7) / 8) << " bytes)\n";
    ss << "Compression Ratio: " << std::fixed << std::setprecision(2) << metrics.compression_ratio << "%\n";
    ss << "Saved: " << (metrics.original_bits - metrics.compressed_bits) << " bits";
    ss << " (" << ((metrics.original_bits - metrics.compressed_bits) / 8) << " bytes)";

    m_results_label->set_text(ss.str());
}

class HuffmanAppWindow : public Gtk::ApplicationWindow
{
public:
    HuffmanAppWindow();
    virtual ~HuffmanAppWindow() {}

private:
    Gtk::Box m_main_box;
    Gtk::Notebook m_notebook;
};

HuffmanAppWindow::HuffmanAppWindow()
    : Gtk::ApplicationWindow(),
      m_main_box(Gtk::Orientation::HORIZONTAL, 0)
{
    set_title("Huffman Coding - Compression Algorithms");
    set_default_size(1150, 800);

    Gtk::Box* sidebar_box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
    sidebar_box->set_halign(Gtk::Align::START);
    sidebar_box->set_valign(Gtk::Align::FILL);

    auto sidebar_style = Gtk::CssProvider::create();
    sidebar_style->load_from_data(".sidebar { background-color: #374151; color: white; padding: 10px; }");
    Gtk::StyleContext::add_provider_for_display(Gdk::Display::get_default(), sidebar_style, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    sidebar_box->add_css_class("sidebar");

    Gtk::Label* header_label = Gtk::make_managed<Gtk::Label>("Applications");
    header_label->add_css_class("title-2");
    sidebar_box->append(*header_label);

    m_notebook.set_scrollable(true);
    m_notebook.set_tab_pos(Gtk::PositionType::LEFT);

    std::vector<std::pair<Glib::ustring, std::vector<std::pair<Glib::ustring, CompressionAlgorithm>>>> apps = {
        {"File Compression", {
            {"ZIP/GZIP/PKZIP", ALGORITHM_ZIP_GZIP},
            {"DEFLATE", ALGORITHM_DEFLATE},
            {"BROTLI", ALGORITHM_BROTLI},
            {"LZ77 Pipeline", ALGORITHM_LZ77}
        }},
        
        {"Image Compression", {
            {"JPEG Encoding", ALGORITHM_JPEG},
            {"PNG Lossless", ALGORITHM_PNG}
        }},
        
        {"Multimedia", {
            {"MP3 Audio", ALGORITHM_MP3},
            {"MPEG Video", ALGORITHM_MPEG}
        }},
        
        {"Web Protocols", {
            {"HTTP/2 HPACK", ALGORITHM_HPACK}
        }},
        
        {"Data Storage", {
            {"Database Compression", ALGORITHM_DATABASE}
        }},
        
        {"Scientific", {
            {"DNA Sequence", ALGORITHM_DNA}
        }}
    };

    for (const auto& app_pair : apps) {
        auto app_name = app_pair.first;
        auto algos = app_pair.second;
        
        auto app_container = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 5);
        app_container->set_margin(15);
        
        auto app_title = Gtk::make_managed<Gtk::Label>(app_name);
        app_title->add_css_class("title-3");
        app_title->set_halign(Gtk::Align::START);
        app_container->append(*app_title);
        
        auto scroll = Gtk::make_managed<Gtk::ScrolledWindow>();
        scroll->set_policy(Gtk::PolicyType::NEVER, Gtk::PolicyType::AUTOMATIC);
        scroll->set_vexpand(true);
        scroll->set_hexpand(true);
        
        auto algo_box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
        algo_box->set_margin(10);
        
        size_t count = 0;
        for (const auto& algo_pair : algos) {
            auto algo_name = algo_pair.first;
            auto algo = algo_pair.second;
            
            auto panel = Gtk::make_managed<AlgorithmPanel>(algo_name, algo);
            algo_box->append(*panel);
            
            count++;
            if (count < algos.size()) {
                auto sep = Gtk::make_managed<Gtk::Separator>();
                algo_box->append(*sep);
            }
        }
        
        scroll->set_child(*algo_box);
        app_container->append(*scroll);
        
        auto tab_label = Gtk::make_managed<Gtk::Label>(app_name);
        m_notebook.append_page(*app_container, *tab_label);
    }

    m_main_box.append(*sidebar_box);
    m_main_box.append(m_notebook);

    m_notebook.set_vexpand(true);
    m_notebook.set_hexpand(true);

    set_child(m_main_box);
}

int main(int argc, char* argv[])
{
    auto app = Gtk::Application::create("org.huffman.compression");
    
    return app->make_window_and_run<HuffmanAppWindow>(argc, argv);
}
